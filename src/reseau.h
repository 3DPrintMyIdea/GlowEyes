// WiFi maison + MQTT (découverte automatique dans Home Assistant) + heure Internet.
// Tout se règle dans l'appli GlowEyes (section « Réseau maison & Home Assistant ») et reste en mémoire.
// src/secrets.h (facultatif, modèle secrets_exemple.h) donne seulement les valeurs du premier démarrage.
//
// Entités créées dans HA (appareil « GlowEyes ») :
//   light Yeux     allumer / éteindre, luminosité, couleur libre, effets = teintes (brun, bleu, rose, violet…)
//   light Nez      allumer / éteindre, luminosité, couleur, effets (fixe, pulsation, clignote, scintille, arc-en-ciel)
//   button Cligner, button Clin d'œil
//   select Style des yeux, number Vivacité / Amplitude / Clignements
//   switch Programmation horaire, update Firmware (mise à jour depuis GitHub)
//   binary_sensor Passage (si PIN_PIR), sensor Batterie (si PIN_VBAT)
#pragma once
#include <ping/ping_sock.h>
#include <WiFi.h>
#include <PubSubClient.h>
const char* accesMdp();              // acces.h : mot de passe de l'appareil
#include <ESPmDNS.h>
#include <esp_mac.h>
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef WIFI_SSID
#define WIFI_SSID ""
#endif
#ifndef WIFI_MDP
#define WIFI_MDP ""
#endif
#ifndef MQTT_HOTE
#define MQTT_HOTE ""
#endif
#ifndef MQTT_PORT
#define MQTT_PORT 1883
#endif
#ifndef MQTT_UTIL
#define MQTT_UTIL ""
#endif
#ifndef MQTT_MDP
#define MQTT_MDP ""
#endif

struct { String ssid, mdp, hote, util, mqmdp; uint16_t port = MQTT_PORT; bool batExt = BATTERIE_EXTERNE, paTjrs = false; uint8_t paDuree = PA_DUREE_MIN; } W;   // paTjrs : WiFi de la créature jamais coupé ; sinon coupé après paDuree min sans téléphone
bool batterieExterne() { return W.batExt; }
// PubSubClient attend la réponse du serveur en boucle serrée, sans rendre la main : la pile réseau ne tournait plus et la réponse
// n'était jamais lue, sauf au démarrage. Après une coupure (Home Assistant redémarré), l'appareil restait donc indisponible.
#include <lwip/sockets.h>
class ClientMQTT : public WiFiClient {
 public:
  bool patient = false;
  int available() override { const int n = WiFiClient::available(); if (!n && patient) delay(1); return n; }
  // Liaison très faible : l'envoi de la bibliothèque insiste 10 s par message, yeux figés. Ici 3 s au plus, puis coupure : nouvel essai 30 s après.
  size_t write(const uint8_t* b, size_t n) override {
    size_t fait = 0; const uint32_t t0 = millis();
    while (fait < n) {
      if (fd() < 0) break;
      const int r = send(fd(), b + fait, n - fait, MSG_DONTWAIT);
      if (r > 0) { fait += r; continue; }
      const bool plein = r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK);
      if (!plein || millis() - t0 > 3000) { JRN.printf("MQTT : envoi %s, coupure\n", plein ? "bloque" : "impossible"); stop(); break; }
      delay(5);
    }
    return fait;
  }
  using WiFiClient::write;
};
static ClientMQTT wifiClient;
static PubSubClient mqtt(wifiClient);
#ifndef CLE_HA
#define CLE_HA "ha_id"                                    // réglage : identifiant Home Assistant repris (appareil d'avant la 1.10)
#endif
static String ID, BASE, MAC6;                            // MAC6 : fin de la vraie MAC ; ID : la même, ou l'identifiant repris d'une ancienne version
static uint32_t tEssai = 0, tPerte = 0, tRelance = 0;
static bool mdnsPret = false, staEnPause = false;

bool paMiseAJour();                                      // web.h
extern bool radioEcoVoulu; void radioPuissance();          // demarrages.h
int paClients(); bool paActif();                         // web.h
void majDemander();                                      // maj.h
void remplirMaj(JsonObject d);

bool reseauConfigure() { return W.ssid.length() > 0; }
static volatile uint32_t tRefus = 0;                      // dernier refus de la box, ou dernière perte du signal
static int canalMaison() { const int c = prefs.getUChar("w_canal", 0); return reseauConfigure() && c >= 1 && c <= 13 ? c : 6; }   // web.h : même canal pour le WiFi de l'appareil, la puce n'a qu'une radio
bool reseauConnecte() { return WiFi.status() == WL_CONNECTED; }
bool mqttConnecte() { return mqtt.connected(); }

void reseauCharger() {
  W.ssid = prefs.getString("w_ssid", WIFI_SSID); W.mdp = prefs.getString("w_mdp", WIFI_MDP);
  W.hote = prefs.getString("m_hote", MQTT_HOTE); W.port = prefs.getUShort("m_port", MQTT_PORT);
  W.util = prefs.getString("m_util", MQTT_UTIL); W.mqmdp = prefs.getString("m_mdp", MQTT_MDP);
  W.batExt = prefs.getBool("alim_ext", BATTERIE_EXTERNE); W.paTjrs = prefs.getBool("pa_tjrs", W.batExt); W.paDuree = max<uint8_t>(1, prefs.getUChar("pa_dur", PA_DUREE_MIN)); radioEcoVoulu = prefs.getBool("w_eco", false);
  PR.nom = prefs.getString("nom", PA_NOM); PR.creature = prefs.getUChar("creature", CREATURE) % NB_CREATURES;
}

// {"ssid", "mdp", "hote", "port", "util", "mqmdp", "bat_ext", "nom", "creature"} : un mot de passe absent ou vide garde l'ancien ; "ssid": "" oublie le WiFi
void reseauSauver(JsonVariantConst d) {
  if (d["ssid"].is<const char*>()) { String s = d["ssid"].as<const char*>(); if (s != W.ssid) W.mdp = ""; W.ssid = s; }
  if (d["mdp"].is<const char*>() && strlen(d["mdp"])) W.mdp = d["mdp"].as<const char*>();
  if (d["hote"].is<const char*>()) W.hote = d["hote"].as<const char*>();
  if (d["port"].is<int>()) W.port = d["port"];
  if (d["util"].is<const char*>()) W.util = d["util"].as<const char*>();
  if (d["mqmdp"].is<const char*>() && strlen(d["mqmdp"])) W.mqmdp = d["mqmdp"].as<const char*>();
  if (d["bat_ext"].is<bool>()) W.batExt = d["bat_ext"];
  if (d["nom"].is<const char*>()) { String n = d["nom"].as<const char*>(); n.trim(); if (n.length() && n.length() <= 24) PR.nom = n; }
  if (d["creature"].is<int>() && d["creature"] != 1) PR.creature = constrain(d["creature"].as<int>(), 0, NB_CREATURES - 1);
  prefs.putString("nom", PR.nom); prefs.putUChar("creature", PR.creature);
  prefs.putString("w_ssid", W.ssid); prefs.putString("w_mdp", W.mdp); prefs.putString("m_hote", W.hote);
  prefs.putUShort("m_port", W.port); prefs.putString("m_util", W.util); prefs.putString("m_mdp", W.mqmdp);
  prefs.putBool("alim_ext", W.batExt);
}

void remplirReseau(JsonObject d) {                       // jamais les mots de passe
  d["ssid"] = W.ssid; d["mdp_ok"] = W.mdp.length() > 0; d["connecte"] = reseauConnecte();
  d["ip"] = reseauConnecte() ? WiFi.localIP().toString() : "";
  d["hote"] = W.hote; d["port"] = W.port; d["util"] = W.util; d["mqmdp_ok"] = W.mqmdp.length() > 0;
  d["mqtt"] = mqtt.connected(); d["bat_ext"] = W.batExt; d["pa_tjrs"] = W.paTjrs; d["pa_dur"] = W.paDuree; d["wifi_eco"] = radioEcoVoulu;
}

// ------------------------------------------------------------------ MQTT
static void publier(const String& sujet, JsonDocument& d, bool retenu = true) {
  String s; serializeJson(d, s); mqtt.publish(sujet.c_str(), s.c_str(), retenu);
}

static void appareil(JsonDocument& d, const char* nom, const char* cle) {
  d["name"] = nom; d["uniq_id"] = "gloweyes_" + ID + "_" + cle;           // l'entité prend le nom de la créature et le sien : light.monrenne_yeux
  d["avty_t"] = BASE + "/dispo";
  JsonObject dev = d["dev"].to<JsonObject>();
  dev["ids"].to<JsonArray>().add("gloweyes_" + ID);
  dev["name"] = nomAppareil(); dev["mdl"] = String(CREATURES[PR.creature].nom) + " " + CARTE_NOM; dev["mf"] = CREDIT_AUTEUR; dev["sw"] = VERSION_RENNE;
  if (reseauConnecte()) dev["cu"] = "http://" + WiFi.localIP().toString() + "/";       // bouton « Visiter » : ouvre l'appli
  d["o"]["name"] = "GlowEyes"; d["o"]["sw"] = VERSION_RENNE; d["o"]["url"] = "https://3dprintmyidea.fr/gloweyes/";
}

static void effacerAncien(const char* type, const char* cle) {        // entité de l'ancien nom GlowDeer (avant 1.5)
  mqtt.publish((String("homeassistant/") + type + "/glowdeer_" + ID + "/" + cle + "/config").c_str(), "", true);
}

static void annoncer(const char* type, const char* cle, JsonDocument& d) {
  effacerAncien(type, cle);
  publier(String("homeassistant/") + type + "/gloweyes_" + ID + "/" + cle + "/config", d);
}

static void annoncerTout();
static int phaseHA = 0;                                  // reprise d'une ancienne entrée : 0 rien en cours, 1 recherche des entrées, 2 attente des coupures
static void retirer(const char* type, const char* cle);
#include "domotique.h"

static void annoncerLumiere(const char* nom, const char* cle, const char* const* effets, int n, bool perso, const char* icone) {
  JsonDocument d; appareil(d, nom, cle);
  d["schema"] = "json"; d["cmd_t"] = BASE + "/" + cle + "/set"; d["stat_t"] = BASE + "/" + cle;
  d["brightness"] = true; d["supported_color_modes"].to<JsonArray>().add("rgb"); d["icon"] = icone;
  d["effect"] = true; JsonArray e = d["effect_list"].to<JsonArray>();
  for (int i = 0; i < n; i++) e.add(haMot(effets[i]));
  if (perso) { e.add(haMot("arc-en-ciel")); e.add(haMot("personnalisée")); }
  annoncer("light", cle, d);
}

static void annoncerBouton(const char* nom, const char* cle, const char* icone) {
  JsonDocument d; appareil(d, nom, cle); d["cmd_t"] = BASE + "/" + cle; d["icon"] = icone;
  annoncer("button", cle, d);
}

static void retirer(const char* type, const char* cle) {               // entité d'une ancienne version : effacée de Home Assistant
  effacerAncien(type, cle);
  mqtt.publish((String("homeassistant/") + type + "/gloweyes_" + ID + "/" + cle + "/config").c_str(), "", true);
}

void etatYeux() { if (!mqtt.connected()) return; JsonDocument d; remplirYeux(d.to<JsonObject>()); haEffet(d, haMot, "effect"); publier(BASE + "/yeux", d); }
void etatNez() { if (!cre().nez || !mqtt.connected()) return; JsonDocument d; remplirNez(d.to<JsonObject>()); haEffet(d, haMot, "effect"); publier(BASE + "/nez", d); }
void etatAnim() { if (!mqtt.connected()) return; JsonDocument d; remplirAnim(d.to<JsonObject>()); haEffet(d, haMot, "style_nom"); haEffet(d, haMot, "caractere_nom"); publier(BASE + "/anim", d); }
void etatProg() { if (mqtt.connected()) mqtt.publish((BASE + "/prog").c_str(), P.actif ? "ON" : "OFF", true); }
void etatMaj() { if (!mqtt.connected()) return; JsonDocument d; remplirMaj(d.to<JsonObject>()); publier(BASE + "/maj", d); }

void publierPassage(bool p) { if (mqtt.connected()) mqtt.publish((BASE + "/passage").c_str(), p ? "ON" : "OFF", true); }
void publierBatterie(int mV) { if (mqtt.connected() && mV > 0) mqtt.publish((BASE + "/batterie").c_str(), String(mV / 1000.f, 2).c_str(), true); }

// ------------------------------------------------------------------ reprise de l'entrée Home Assistant d'avant la 1.10
// Jusqu'à la 1.9.1 l'identifiant était faux (MAC lue trop tôt) et pouvait changer d'un démarrage à l'autre. Au premier démarrage
// après la mise à jour, on cherche celui que cet appareil utilisait juste avant et on le garde pour toujours : même entrée dans
// Home Assistant, donc mêmes automatisations. Le sien porte le même nom, une version d'avant la 1.10, et n'est plus en ligne :
// soit il se coupe sous nos yeux (le serveur MQTT met ≈ 20 s à s'en apercevoir), soit c'est l'entrée hors ligne à la version la
// plus récente. Un autre appareil en ligne n'est jamais pris. En cas de doute (doublons de même version) : la vraie MAC.
// Rien n'est jamais effacé.
#define HA_MAX 24
struct AncienHA { String id, sw; bool enLigne = false, coupe = false, vu = false; };
static AncienHA* anciens = nullptr;
static int nAnciens = 0;
static uint32_t tPhaseHA = 0;
static int compareVersions(const String& a, const String& b);   // maj.h

static bool repriseHAUtile() {
#ifdef ESSAI_HA
  return !prefs.isKey(CLE_HA);
#endif
  return !prefs.getBool("pa_suf", true) && !prefs.isKey(CLE_HA);        // appareil déjà réglé avant la 1.10, première fois
}

static bool recuHA(const String& s, const String& v) {   // messages de la recherche
  static const char DEBUT[] = "homeassistant/light/gloweyes_";
  if (s.startsWith("homeassistant/")) {
    if (phaseHA != 1 || nAnciens >= HA_MAX || !s.startsWith(DEBUT) || !s.endsWith("/yeux/config")) return true;
    const String id = s.substring(sizeof(DEBUT) - 1, s.length() - 12);
    JsonDocument d;
    if (id == MAC6 || deserializeJson(d, v)) return true;
    const String nom = d["dev"]["name"] | "", sw = d["dev"]["sw"] | "";
    if (nom.equalsIgnoreCase(PR.nom) && sw.length() && compareVersions(sw, "1.10") < 0) { anciens[nAnciens].id = id; anciens[nAnciens++].sw = sw; }
    return true;
  }
  if (!s.endsWith("/dispo")) return false;
  for (int i = 0; i < nAnciens; i++) if (s == "gloweyes/" + anciens[i].id + "/dispo") {
    if (v == "online") anciens[i].enLigne = true;
    else if (v == "offline" && anciens[i].enLigne) anciens[i].coupe = true;
    anciens[i].vu = true;
  }
  return true;
}

static void recu(char* sujet, byte* data, unsigned int n) {
  String s(sujet), v((const char*)data, n);
  if (phaseHA && recuHA(s, v)) return;
  if (haRecu(s, v)) return;
  if (s.endsWith("/cligner")) { cligner(); return; }
  if (s.endsWith("/clin")) { clinDoeil(); return; }
  if (s.endsWith("/maj/installer")) { majDemander(); return; }
  if (s.endsWith("/prog/set")) { JsonDocument d; d["actif"] = v == "ON"; commandeProg(d.as<JsonVariantConst>()); return; }
  const String a = BASE + "/anim/";
  if (s.startsWith(a) && s.endsWith("/set")) {                         // renne/xxxxxx/anim/<clé>/set
    String cle = s.substring(a.length(), s.length() - 4);
    JsonDocument d;
    d[cle] = haClef(v.c_str());
    commandeAnim(d.as<JsonVariantConst>()); return;
  }
  JsonDocument d; if (deserializeJson(d, data, n)) return;
  haEffet(d, haClef, "effect");
  if (s.endsWith("/yeux/set")) commandeYeux(d.as<JsonVariantConst>());
  else if (s.endsWith("/nez/set")) commandeNez(d.as<JsonVariantConst>());
}

#define MQTT_ATTENTE_MS 600                              // un serveur de la maison répond en quelques ms
static void annoncerTout();
static void connecterMQTT() {
  wifiClient.patient = true; wifiClient.setConnectionTimeout(MQTT_ATTENTE_MS);
  const bool ok = mqtt.connect(("gloweyes-" + ID).c_str(), W.util.c_str(), W.mqmdp.c_str(), (BASE + "/dispo").c_str(), 0, true, "offline");
  wifiClient.patient = false;
  if (!ok) {
    JRN.printf("MQTT : échec (%d)\n", mqtt.state()); return;
  }
  JRN.println("MQTT connecté");
  if (repriseHAUtile()) {                                // l'annonce attend la fin de la recherche (une minute au plus, une seule fois)
    delete[] anciens; anciens = new AncienHA[HA_MAX]; nAnciens = 0; phaseHA = 1; tPhaseHA = millis();
    mqtt.subscribe("homeassistant/light/+/yeux/config");
    return;
  }
  annoncerTout();
}

void memoireRendre();                                    // tables des yeux, refaites toutes seules à l'image suivante
static void annoncerTout() {
  if (ESP.getFreeHeap() < 42000) memoireRendre();        // une vingtaine de messages, jusqu'à 18 ko en attente sur un WiFi faible
  haLangueLire();
  mqtt.publish((BASE + "/dispo").c_str(), "online", true);
  annoncerLumiere(tr("Yeux", "Eyes"), "yeux", TEINTE_NOM, NB_TEINTES, true, "mdi:eye");
  if (cre().nez) annoncerLumiere(tr("Nez", "Nose"), "nez", NEZ_EFFETS, NB_NEZ_EFFETS, false, "mdi:circle");
  else { retirer("light", "nez"); mqtt.publish((BASE + "/nez").c_str(), "", true); }      // pas de nez lumineux : ancienne entité effacée
  annoncerBouton(tr("Cligner", "Blink"), "cligner", "mdi:eye-refresh");
  annoncerBouton(tr("Clin d'œil", "Wink"), "clin", "mdi:emoticon-wink");
  { JsonDocument d; appareil(d, tr("Caractère", "Temperament"), "caractere");
    d["cmd_t"] = BASE + "/anim/caractere/set"; d["stat_t"] = BASE + "/anim"; d["val_tpl"] = "{{ value_json.caractere_nom }}";
    JsonArray o = d["options"].to<JsonArray>(); for (int i = 0; i < NB_CARACTERES; i++) o.add(haMot(CARACTERES[i].nom));
    d["icon"] = "mdi:eye-settings"; annoncer("select", "caractere", d); }
  { JsonDocument d; appareil(d, tr("Style des yeux", "Eye style"), "style_yeux");
    d["cmd_t"] = BASE + "/anim/style/set"; d["stat_t"] = BASE + "/anim"; d["val_tpl"] = "{{ value_json.style_nom }}";
    JsonArray o = d["options"].to<JsonArray>(); for (int i = 0; i < NB_STYLES; i++) o.add(haMot(STYLES[i]));
    d["icon"] = "mdi:eye-outline"; annoncer("select", "style_yeux", d); }
  retirer("select", "style"); retirer("number", "vivacite"); retirer("number", "amplitude"); retirer("number", "clignement");
  { JsonDocument d; appareil(d, tr("Programmation horaire", "Schedule"), "prog");
    d["cmd_t"] = BASE + "/prog/set"; d["stat_t"] = BASE + "/prog"; d["icon"] = "mdi:calendar-clock"; annoncer("switch", "prog", d); }
  { JsonDocument d; appareil(d, "Firmware", "maj");
    d["stat_t"] = BASE + "/maj"; d["cmd_t"] = BASE + "/maj/installer"; d["pl_inst"] = "install";
    d["dev_cla"] = "firmware"; d["ent_cat"] = "config"; annoncer("update", "maj", d); }
#if PIN_PIR >= 0
  { JsonDocument d; appareil(d, tr("Passage", "Motion"), "passage"); d["stat_t"] = BASE + "/passage"; d["dev_cla"] = "motion"; annoncer("binary_sensor", "passage", d); }
#endif
#if PIN_VBAT >= 0
  { JsonDocument d; appareil(d, tr("Batterie", "Battery"), "batterie"); d["stat_t"] = BASE + "/batterie"; d["dev_cla"] = "voltage";
    d["unit_of_meas"] = "V"; d["stat_cla"] = "measurement"; annoncer("sensor", "batterie", d); }
#endif
  for (const char* t : {"/yeux/set", "/nez/set", "/cligner", "/clin", "/anim/+/set", "/prog/set", "/maj/installer"})
    mqtt.subscribe((BASE + t).c_str());
  etatYeux(); etatNez(); etatAnim(); etatProg(); etatMaj(); publierBatterie(vbat_mV()); haAnnoncer();
}

static void repriseHABoucle() {
  if (!phaseHA) return;
  if (!mqtt.connected()) { phaseHA = 0; return; }        // coupure pendant la recherche : tout reprend à la prochaine connexion
  const uint32_t d = millis() - tPhaseHA;
  if (phaseHA == 1) {
    if (d < 3000) return;
    mqtt.unsubscribe("homeassistant/light/+/yeux/config");
    for (int i = 0; i < nAnciens; i++) mqtt.subscribe(("gloweyes/" + anciens[i].id + "/dispo").c_str());
    phaseHA = 2; tPhaseHA = millis();
    return;
  }
  int coupe = -1, enLigne = 0, recent = -1; bool doute = false;
  for (int i = 0; i < nAnciens; i++) {
    if (anciens[i].coupe) coupe = i;
    else if (anciens[i].enLigne) enLigne++;
    else if (anciens[i].vu) {
      const int c = recent < 0 ? 1 : compareVersions(anciens[i].sw, anciens[recent].sw);
      if (c > 0) { recent = i; doute = false; } else if (c == 0) doute = true;
    }
  }
  if (d < 3000 || (coupe < 0 && enLigne > 0 && d < 60000)) return;      // une entrée encore en ligne : la nôtre, pas encore coupée, ou un autre appareil
  const String id = coupe >= 0 ? anciens[coupe].id : recent >= 0 && !doute ? anciens[recent].id : MAC6;
  for (int i = 0; i < nAnciens; i++) mqtt.unsubscribe(("gloweyes/" + anciens[i].id + "/dispo").c_str());
  JRN.printf("Home Assistant : %d ancienne(s) entrée(s), identifiant gardé %s\n", nAnciens, id.c_str());
  delete[] anciens; anciens = nullptr; nAnciens = 0; phaseHA = 0;
  prefs.putString(CLE_HA, id);
  if (id == MAC6) { annoncerTout(); return; }
  ID = id; BASE = "gloweyes/" + ID;
  mqtt.disconnect(); tEssai = (millis() - 27000) | 1;    // nouvelle connexion dans 3 s : le message « offline » de secours doit porter le bon identifiant
}

// ------------------------------------------------------------------ démarrage et boucle
void reseauDemarrer() {
  uint8_t m[6] = {}; esp_read_mac(m, ESP_MAC_WIFI_STA);  // lue dans la puce : WiFi.macAddress() ne rend rien avant le démarrage du WiFi
                                                         // (identifiant faux et changeant dans Home Assistant jusqu'à la 1.9.1)
  char b[7]; snprintf(b, sizeof b, "%02x%02x%02x", m[3], m[4], m[5]); MAC6 = ID = b;
#ifndef ESSAI_HA
  if (!prefs.getBool("pa_suf", true))                                  // appareil d'avant la 1.10 seulement
#endif
    ID = prefs.getString(CLE_HA, MAC6);
  BASE = "gloweyes/" + ID;
  if (!reseauConfigure()) return;
  WiFi.onEvent([](arduino_event_id_t, arduino_event_info_t i) { tRefus = millis() | 1;   // journal : raison donnée par la puce (2 / 15 mot de passe, 201 introuvable, 200 signal perdu...)
    JRN.printf("WiFi maison refusé ou perdu : raison %d, %d dBm, à %lu ms\n", i.wifi_sta_disconnected.reason, i.wifi_sta_disconnected.rssi, (unsigned long)millis()); }, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.mode(WIFI_STA); WiFi.setHostname(nomReseau().c_str()); radioPuissance();
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN); WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);   // plusieurs bornes du même nom : la plus forte, pas la première entendue
  WiFi.begin(W.ssid.c_str(), W.mdp.c_str());
  if (W.batExt) WiFi.setSleep(false);                    // batterie externe : radio toujours active, ≈ 80 mA tirés en continu
  mqtt.setServer(W.hote.c_str(), W.port); mqtt.setCallback(recu); mqtt.setBufferSize(1536); mqtt.setSocketTimeout(2);
  tPerte = millis();
}

// La carte peut se croire connectée alors que la box ne lui répond plus : on interroge la box toutes les 10 s et, après 35 s
// de silence, on refait la connexion. Seulement avec une box qui a déjà répondu un jour (w_rep) : certaines ignorent ces demandes.
static volatile uint32_t tReponse = 0;
static volatile bool aRepondu = false;
static esp_ping_handle_t veilleBox = nullptr;
static void veilleDemarrer() {
  if (veilleBox) { esp_ping_stop(veilleBox); esp_ping_delete_session(veilleBox); veilleBox = nullptr; }
  esp_ping_config_t c = ESP_PING_DEFAULT_CONFIG();
  ip_addr_set_ip4_u32(&c.target_addr, (uint32_t)WiFi.gatewayIP());
  c.count = ESP_PING_COUNT_INFINITE; c.interval_ms = 10000; c.timeout_ms = 2000;
  esp_ping_callbacks_t r = {}; r.on_ping_success = [](esp_ping_handle_t, void*) { tReponse = millis(); aRepondu = true; };
  tReponse = millis();
  if (esp_ping_new_session(&c, &r, &veilleBox) == ESP_OK) esp_ping_start(veilleBox); else veilleBox = nullptr;
}
static bool depuis(uint32_t t, uint32_t ms) { return (int32_t)(millis() - t) > (int32_t)ms; }   // signé : t peut venir d'une autre tâche, 1 ms en avance
static void reconnecter() { WiFi.begin(W.ssid.c_str(), W.mdp.c_str()); }

// Plusieurs bornes du même nom (box et répéteur) : si la box refuse juste après un rallumage, la puce se rabat sur l'autre, parfois
// très faible, et y reste. Signal faible : on regarde s'il y a nettement mieux (20 s après la connexion, puis 2 min, puis toutes les
// 10 min), et on ne change que pour au moins 10 dB de gagnés. Jamais pendant qu'un téléphone est sur le WiFi de l'appareil.
static uint32_t tBorne = 0, attenteBorne = 20000;
static bool chercheBorne = false;
bool liaisonPrete() { const int s = WiFi.RSSI(); return s && (s >= -72 || (attenteBorne > 20000 && !chercheBorne) || paClients() > 0); }   // 0 : changement de borne en cours. Signal correct, ou rien de mieux à attendre
static void meilleureBorne() {
  if (chercheBorne) {
    const int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_RUNNING) return;
    chercheBorne = false;
    int mieux = -127;
    for (int i = 0; i < n; i++) if (WiFi.SSID(i) == W.ssid && WiFi.BSSIDstr(i) != WiFi.BSSIDstr()) mieux = max(mieux, (int)WiFi.RSSI(i));
    WiFi.scanDelete();
    const int ici = WiFi.RSSI();
    if (mieux >= ici + 10 && !paClients()) {
      JRN.printf("WiFi maison : borne plus proche trouvee (%d dBm au lieu de %d), changement\n", mieux, ici);
      WiFi.disconnect(false, false); reconnecter();
    }
    return;
  }
  if (!depuis(tBorne, attenteBorne)) return;
  tBorne = millis(); attenteBorne = attenteBorne < 120000 ? 120000 : 600000;
  if (WiFi.RSSI() < -72 && !paClients() && !paMiseAJour()) chercheBorne = WiFi.scanNetworks(true, false) == WIFI_SCAN_RUNNING;
}

// Une ligne avec les images/s : dit si la carte se croit connectée, en pause, et si un téléphone est sur son propre WiFi.
void reseauJournal() {
  if (!reseauConfigure()) return;
  Serial.printf("WiFi : etat %d, %d dBm, canal %d, %d telephone(s), pause %d, veille %d, borne %s, memoire %u ko, au plus bas %u ko\n", (int)WiFi.status(), (int)WiFi.RSSI(), (int)WiFi.channel(), paClients(), staEnPause, (int)WiFi.getSleep(), WiFi.BSSIDstr().c_str(), (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMinFreeHeap() / 1024));
}

void reseauBoucle() {
  if (!reseauConfigure()) return;
  static bool etait = false, dejaPause = false;
  if (!reseauConnecte()) {
    etait = false;
    // La puce réessaie seule si la box est introuvable, mais abandonne sur un refus. Cas courant : rallumé juste après une coupure,
    // la box le croit encore connecté et le fait patienter (raison 208). Sans nouvelle depuis 8 s : on redemande.
    if (!staEnPause && paClients() == 0 && tRefus && depuis(tRefus, 8000)) { tRefus = millis() | 1; reconnecter(); }
    // Tant que le WiFi maison est introuvable, ses recherches perturbent le point d'accès : on les suspend
    // pendant qu'un téléphone est connecté à GlowEyes, avec un essai par minute : un téléphone resté accroché
    // (il se reconnecte tout seul) laissait sinon l'appareil hors du WiFi maison sans fin. Sans téléphone : toutes les 2 min.
    // Même sans téléphone : une recherche continuelle change de canal sans arrêt et rend le WiFi de la créature invisible. 65 s pour une box
    // qui redémarre, puis 45 s stable et un essai de 12 s, en boucle.
    if (!staEnPause && paActif() && millis() - tPerte > (dejaPause ? 12000u : paClients() > 0 ? 20000u : 65000u)) { dejaPause = true; WiFi.disconnect(false, false); staEnPause = true; tRelance = millis(); }
    if (staEnPause ? millis() - tRelance > (paClients() ? 60000u : paActif() ? 45000u : 5000u) : millis() - tPerte > 120000 && millis() - tRelance > 120000) {
      tRelance = millis(); staEnPause = false; tPerte = millis(); reconnecter();
    }
    return;
  }
  tPerte = millis(); staEnPause = dejaPause = false;
  if (!etait) { etait = true; veilleDemarrer(); if (attenteBorne > 20000) tBorne = millis(); }
  meilleureBorne();
  if (aRepondu && !prefs.getBool("w_rep", false)) prefs.putBool("w_rep", true);
  aRepondu = false;
  if (depuis(tReponse, 35000) && prefs.getBool("w_rep", false)) {
    JRN.println("WiFi maison : la box ne repond plus, nouvelle connexion");
    WiFi.disconnect(false, false); etait = false; reconnecter(); return;
  }
  if (!mdnsPret) {
    MDNS.begin(nomReseau().c_str()); mdnsPret = true; MDNS.addService("http", "tcp", 80);   // appli : http://gloweyes.local
    configTzTime(P.tz, "pool.ntp.org", "time.cloudflare.com");
    if (WiFi.channel() != prefs.getUChar("w_canal", 0)) prefs.putUChar("w_canal", WiFi.channel());
    JRN.printf("WiFi maison : %s, canal %d, %d dBm\n", WiFi.localIP().toString().c_str(), (int)WiFi.channel(), (int)WiFi.RSSI());
  }
  // Serveur éteint : chaque essai arrête les yeux jusqu'à la limite (MQTT_ATTENTE_MS). Toutes les 30 s, puis toutes les 2 min après 4 échecs.
  static uint8_t echecs = 0;
  if (mqtt.connected()) { if (millis() - tEssai > 15000) echecs = 0; }                       // coupé pendant l'annonce (WiFi faible) : compte comme un échec
  else if (W.hote.length() && liaisonPrete() && ESP.getFreeHeap() > 24000 && (tEssai == 0 || millis() - tEssai > (echecs < 4 ? 30000u : 120000u))) { tEssai = millis(); connecterMQTT(); if (echecs < 4) echecs++; }
  mqtt.loop();
  repriseHABoucle(); haBoucle();
}
