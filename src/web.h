// GlowEyes : point d'accès WiFi du renne + appli web de pilotage (portail captif). Inclus par main.cpp.
//   Se connecter au WiFi de l'appareil (nom et mot de passe : acces.h), la page s'ouvre toute seule,
//   sinon http://192.168.4.1. Avec le WiFi maison : http://gloweyes.local ou l'adresse IP du renne.
// Le point d'accès reste allumé en permanence (réglage d'origine), ou W.paDuree minutes après la mise sous tension ou le réveil,
// et tant qu'un téléphone y est connecté. Il coûte ≈ 80 mA : 0 = toujours allumé (renne sur secteur).
// Avec une batterie externe (réglage de l'appli), il reste toujours allumé : ce courant l'empêche de se couper.
// Avec le WiFi maison, l'appli reste joignable sur le réseau de la maison même quand le point d'accès est coupé.
#pragma once
#include <new>
#include <esp_wifi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <lwip/tcpip.h>
#include <lwip/priv/tcp_priv.h>
#include "page_web.h"      // source lisible (sert aux vérifications à la compilation)
#include "page_web_gz.h"   // ce qui est réellement envoyé : la même page en gzip
#include "renne_appli.h"   // têtes des créatures dans l'appli (WebP)
#include "lapin_appli.h"
static_assert(creditContenu(PAGE_WEB, ">" CREDIT_AUTEUR "</a>") && creditContenu(PAGE_WEB, "href=\"" CREDIT_MW "\""),
              "Required Notice (LICENSE): the app footer must keep the 3DPrint My Idea credit / garder la mention 3DPrint My Idea en bas de l'appli");
#include "icone.h"

static WebServer srv(80); static bool srvPause = false;
static DNSServer dns;
static bool paOn = false, srvOn = false, majEnCours = false, envoiBon = false;
static const char* envoiRefus = nullptr;                              // fichier .bin refusé : « SIGNATURE » ou « CARTE », traduit par l'appli
static FichierSigne fichier;
static uint32_t tDernierUsage = 0, tRedemarrer = 0;

bool paActif() { return paOn; }
void paDemarrer();
int paClients() {
  return paOn ? WiFi.softAPgetStationNum() : 0; }
bool paMiseAJour() { return majEnCours; }

// Tout ce qui est long part au rythme de la liaison, sans jamais l'attendre : les yeux continuent de bouger. Bloqué 6 s, ou 25 s en tout : le téléphone redemandera.
void imageBoucle();                                                     // main.cpp
static bool envoyerDoux(const char* b, size_t n) {
  NetworkClient& c = srv.client(); const uint32_t t0 = millis(); uint32_t avance = t0;
  const uint32_t garde = constrain((int)ESP.getFreeHeap() - 5000, 10000, 40000);     // ce qui est en route sur le réseau : 5 ko environ
  size_t i = 0; while (i < n && c.fd() >= 0 && millis() - avance < 6000 && millis() - t0 < 25000) {
    if (ESP.getFreeHeap() > garde || millis() - avance > 150) {        // mémoire juste : on laisse d'abord partir ce qui est en route
      const int r = send(c.fd(), b + i, min<size_t>(1436, n - i), MSG_DONTWAIT);
      if (r > 0) { i += r; avance = millis(); continue; }
      if (r == 0 || (errno != EAGAIN && errno != EWOULDBLOCK)) break;
    }
    imageBoucle(); delay(2);
  }
  return i == n;
}
static void envoyerEtat() {
  static const uint8_t origine = majOrigine();
  M.tAppli = millis() | 1; versionConfirmee();                         // l'appli répond : cette version est bonne
  if (X.maison || (paOn && srv.client().localIP() == WiFi.softAPIP())) appliOuverte = true;   // demandé par la page elle-même, pas par les sondes du téléphone
  String out;
  {                                                                    // le brouillon rend sa mémoire avant l'envoi : les deux ensemble ne tenaient pas toujours
  JsonDocument d;
  d["nom"] = nomAppareil(); d["creature"] = cre().nom; d["soins"] = nbSoins; d["hote_local"] = nomReseau(); d["wifi"] = nomWifi();
  d["langue"] = langue == 1 ? "fr" : langue == 2 ? "en" : "";
  JsonArray st = d["styles"].to<JsonArray>(); for (int i = 0; i < NB_STYLES; i++) st.add(STYLES[i]);
  JsonArray cr = d["creatures"].to<JsonArray>(); for (int i = 0; i < NB_CREATURES; i++) if (i < CREATURES_APPLI) cr.add(CREATURES[i].nom); d["version"] = VERSION_RENNE; d["credit"] = CREDIT_LIGNE; d["carte"] = CARTE_NOM; d["depot"] = DEPOT_GITHUB;
  remplirYeux(d["yeux"].to<JsonObject>());
  if (cre().nez) remplirNez(d["nez"].to<JsonObject>());                // l'appli ne montre l'onglet Nez que s'il y a une LED
  remplirAnim(d["anim"].to<JsonObject>());
  remplirPack(d["pack"].to<JsonObject>());
  remplirProg(d["prog"].to<JsonObject>());
  remplirReseau(d["reseau"].to<JsonObject>());
  JsonObject m = d["maj"].to<JsonObject>();
  m["derniere"] = M.derniere; m["notes"] = M.notes; m["erreur"] = M.erreur; m["bas"] = prefs.getUShort("m_bas", 0); m["dispo"] = majDisponible(); m["en_cours"] = M.enCours; m["auto"] = M.autoOn; m["origine"] = origine;
  JsonArray t = d["teintes"].to<JsonArray>();
  for (int i = 0; i < NB_TEINTES; i++) {
    JsonObject o = t.add<JsonObject>(); o["n"] = TEINTE_NOM[i];
    JsonArray c = o["c"].to<JsonArray>(); for (int k = 3; k < 6; k++) c.add(cre().teintes[i][k]);
  }
  JsonArray e = d["effets"].to<JsonArray>(); for (int i = 0; i < NB_NEZ_EFFETS; i++) e.add(NEZ_EFFETS[i]);
  if (PIN_VBAT >= 0) d["batterie"] = vbat_mV();
  d["rssi"] = WiFi.RSSI(); d["duree_s"] = millis() / 1000; d["reveil"] = (int)esp_reset_reason();   // 1 branché, 3 redémarré exprès, 4 à 7 plantage, 9 tension trop basse
 
  d["ips"] = roundf(imagesParSeconde * 10) / 10; d["memoire"] = ESP.getFreeHeap(); d["bloc"] = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);   // diagnostic : RAM libre
  remplirDemarrages(d);
  d["pa_min"] = batterieExterne() || W.paTjrs ? 0 : W.paDuree; d["pa"] = paOn;
  out.reserve(measureJson(d) + 1); serializeJson(d, out);
  }
  srv.sendHeader("Cache-Control", "no-store"); srv.setContentLength(out.length());
  srv.send(200, "application/json", ""); envoyerDoux(out.c_str(), out.length());
}

static bool lire(JsonDocument& d) {
  if (deserializeJson(d, srv.arg("plain"))) { srv.send(400, "text/plain", "JSON"); return false; }
  return true;
}

static void commande(void (*f)(JsonVariantConst)) {
  JsonDocument d; if (!lire(d)) return;
  f(d.as<JsonVariantConst>());
  envoyerEtat();
}

static void portail() {                                               // toute autre adresse : renvoi vers la page (portail captif)
  if (!paOn || srv.client().localIP() != WiFi.softAPIP()) { srv.send(404, "text/plain", "404"); return; }
  srv.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  srv.send(302, "text/plain", "");
}

#include "garde.h"          // qui a le droit de piloter l'appareil

static void scanner() {                                               // réseaux WiFi visibles, du plus fort au plus faible
  int n = WiFi.scanNetworks(false, false);
  JsonDocument d; JsonArray a = d.to<JsonArray>();
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i); bool deja = false;
    if (!s.length()) continue;
    for (JsonVariant v : a) if (s == v.as<const char*>()) deja = true;
    if (!deja) a.add(s);
  }
  WiFi.scanDelete();
  String out; serializeJson(d, out); srv.send(200, "application/json", out);
}

static void envoyerPage() { srv.setContentLength(sizeof PAGE_WEB_GZ); srv.send(200, "text/html", ""); envoyerDoux((const char*)PAGE_WEB_GZ, sizeof PAGE_WEB_GZ); }
static void demarrerServeur() {
  if (srvOn) return;
  static bool pose = false; if (!pose) { pose = true; gardeInstaller(srv); }
  srv.on("/", HTTP_GET, [] { srv.sendHeader("Cache-Control", "no-store"); srv.sendHeader("Content-Encoding", "gzip");
                               envoyerPage(); });
  srv.on("/etat", HTTP_GET, envoyerEtat);
  srv.on("/journal", HTTP_GET, [] { srv.sendHeader("Cache-Control", "no-store"); srv.send(200, "text/plain; charset=utf-8", JRN.lire()); });   // pour « Envoyer un diagnostic »
  srv.on("/icone.png", HTTP_GET, [] { srv.sendHeader("Cache-Control", "max-age=604800"); srv.send_P(200, "image/png", (const char*)ICONE_PNG, sizeof ICONE_PNG); });
  srv.on("/renne.webp", HTTP_GET, [] { srv.sendHeader("Cache-Control", "max-age=604800"); srv.send_P(200, "image/webp", (const char*)RENNE_WEBP, sizeof RENNE_WEBP); });
  srv.on("/lapin.webp", HTTP_GET, [] { srv.sendHeader("Cache-Control", "max-age=604800"); srv.send_P(200, "image/webp", (const char*)LAPIN_WEBP, sizeof LAPIN_WEBP); });
  srv.on("/icone.svg", HTTP_GET, [] { srv.sendHeader("Cache-Control", "max-age=604800"); srv.sendHeader("Content-Encoding", "gzip"); srv.send_P(200, "image/svg+xml", (const char*)ICONE_SVG_GZ, sizeof ICONE_SVG_GZ); });
  srv.on("/logo.svg", HTTP_GET, [] { srv.sendHeader("Cache-Control", "max-age=604800"); srv.sendHeader("Content-Encoding", "gzip"); srv.send_P(200, "image/svg+xml", (const char*)LOGO_SVG_GZ, sizeof LOGO_SVG_GZ); });
  srv.on("/yeux", HTTP_POST, [] { commande(commandeYeux); });
  srv.on("/nez", HTTP_POST, [] { commande(commandeNez); });
  srv.on("/anim", HTTP_POST, [] { commande(commandeAnim); });
  srv.on("/pack", HTTP_POST, [] {                                     // option « GlowEyes+ » : clé ou réglages
    JsonDocument d; if (!lire(d)) return;
    if (d["cle"].is<const char*>()) { if (licenceActiver(d["cle"].as<String>())) envoyerEtat(); else srv.send(400, "text/plain", "CLE"); return; }
    if (d["verifier"] | false) { licDemandee = true; srv.send(204); return; }
    if (d["telecharger"] | false) { editionDemander(500); envoyerEtat(); return; }
    if (d["essai"] | false) { if (essaiCommencer()) envoyerEtat(); else srv.send(403, "text/plain", "ESSAI"); return; }
    if (!packOuvert) { srv.send(403, "text/plain", "PACK"); return; }
    commandePack(d.as<JsonVariantConst>()); if (d["etat"] | false) envoyerEtat(); else srv.send(204);
  });
  srv.on("/suivi", HTTP_POST, [] { JsonDocument d; if (!lire(d)) return; suiviRegler(d["ok"] | false); envoyerEtat(); });   // statistiques acceptées ou refusées
  srv.on("/angle", HTTP_POST, [] {                                    // envoyé en continu pendant qu'on tourne le disque : réponse vide
    JsonDocument d; if (!lire(d)) return;
    if (!packOuvert) { srv.send(403, "text/plain", "PACK"); return; }
    commandeAngle(d["g"] | (int)angleG, d["d"] | (int)angleD, d["mire"].is<bool>() ? (int)d["mire"].as<bool>() : -1); srv.send(204);
  });
  srv.on("/prog", HTTP_POST, [] { commande(commandeProg); });
  srv.on("/heure", HTTP_POST, [] { JsonDocument d; if (!lire(d)) return; reglerHeure((time_t)d["t"].as<uint32_t>()); envoyerEtat(); });
  srv.on("/langue", HTTP_POST, [] {                                   // {"l": "fr" | "en"} : langue du téléphone, pour l'écran de test
    JsonDocument d; if (!lire(d)) return;
    const char* l = d["l"] | ""; const uint8_t v = !strcmp(l, "fr") ? 1 : !strcmp(l, "en") ? 2 : 0;
    if (v && v != langue) { langue = v; prefs.putUChar("langue", v); }
    srv.send(204);
  });
  srv.on("/cligner", HTTP_POST, [] { cligner(); srv.send(204); });
  srv.on("/clin", HTTP_POST, [] { clinDoeil(); srv.send(204); });
  srv.on("/scan", HTTP_GET, scanner);
  srv.on("/reseau", HTTP_POST, [] {                                   // nouveaux réglages : redémarrage dans 1,5 s
    JsonDocument d; if (!lire(d)) return;
    if (d["pa_tjrs"].is<bool>() || d["pa_dur"].is<int>() || d["wifi_eco"].is<bool>()) {                                    // celui-ci s'applique tout de suite, sans redémarrer
      if (d["pa_tjrs"].is<bool>()) { W.paTjrs = d["pa_tjrs"]; prefs.putBool("pa_tjrs", W.paTjrs); }
      if (d["pa_dur"].is<int>()) { W.paDuree = constrain(d["pa_dur"].as<int>(), 1, 240); prefs.putUChar("pa_dur", W.paDuree); }
      if (d["wifi_eco"].is<bool>()) { radioEcoVoulu = d["wifi_eco"]; prefs.putBool("w_eco", radioEcoVoulu); radioPuissance(); }
      tDernierUsage = millis();
      envoyerEtat(); if (W.paTjrs && !paOn) paDemarrer(); return;
    }
    if (parWifiAppareil(srv) && strlen(d["ssid"] | "")) gardeMiseEnService();    // ce téléphone sera reconnu tout seul sur le WiFi de la maison
    reseauSauver(d.as<JsonVariantConst>()); srv.send(200, "text/plain", "OK"); tRedemarrer = millis() | 1;
  });
  srv.on("/usine", HTTP_POST, [] {                                    // corps « EFFACER » exigé : jamais par accident
    if (srv.arg("plain") != "EFFACER") { srv.send(400, "text/plain", "EFFACER ?"); return; }
    srv.sendHeader("Connection", "close"); srv.send(200, "text/plain", "OK"); delay(500);
    remiseAZero();
  });
  srv.on("/maj/verifier", HTTP_POST, [] { majVerifier(); envoyerEtat(); });
  srv.on("/maj/auto", HTTP_POST, [] { JsonDocument d; if (!lire(d)) return; majAutoRegler(d["on"] | false); envoyerEtat(); });
  srv.on("/maj/installer", HTTP_POST, [] { majDemander(); srv.send(202, "text/plain", "OK"); });
  srv.on("/maj/neuf", HTTP_POST, [] {                                 // dernière version, réinstallée : « REPARER » garde les réglages, « EFFACER » les efface ensuite
    const String c = srv.arg("plain"); if (c != "EFFACER" && c != "REPARER") { srv.send(400, "text/plain", "EFFACER ?"); return; }
    if (!reseauConnecte()) { srv.send(409, "text/plain", "WIFI"); return; }
    M.erreur = ""; majNeuf(c == "EFFACER" ? 1 : 2); srv.send(202, "text/plain", "OK");
  });
  srv.on("/maj/controle", HTTP_POST, [] {                             // fichier choisi dans l'appli : signature contrôlée avant tout envoi
    JsonDocument d; if (!lire(d)) return;                              // {"carte", "version", "sha": hexa, "sig": base64} ; revérifié à la réception
    const char* c = d["carte"] | ""; const char* x = d["sha"] | "";
    uint8_t sha[32]; bool ok = strlen(x) == 64;
    for (int i = 0; ok && i < 32; i++) { const char h[3] = { x[2 * i], x[2 * i + 1], 0 }; char* f; sha[i] = strtoul(h, &f, 16); ok = f == h + 2; }
    srv.send(200, "text/plain", strcmp(c, CARTE_NOM) ? "CARTE" : ok && origineVerifier(c, d["version"] | "", sha, d["sig"] | "") == ORIGINE_VERIFIEE ? "OK" : "SIGNATURE");
  });
  srv.on("/maj", HTTP_POST, [] {                                      // firmware envoyé depuis le navigateur
    const bool ok = envoiBon;
    srv.sendHeader("Connection", "close");
    srv.send(200, "text/plain", ok ? "OK" : envoiRefus ? envoiRefus : Update.errorString());
    envoiBon = false; envoiRefus = nullptr;
    if (ok) { delay(500); ESP.restart(); }
    majEnCours = false;
    progressionFin(false);
  }, [] {
    HTTPUpload& u = srv.upload();                                      // appelé pendant la réception, avant la garde commune : vérifié ici
    if (u.status == UPLOAD_FILE_START) G.envoiPermis = envoiAutorise(srv);
    if (!G.envoiPermis) return;
    if (u.status == UPLOAD_FILE_START) { majEnCours = true; envoiBon = false; envoiRefus = nullptr; progressionTexte("Installation"); progressionDebut(); memoireRendre(); fichier.debut(); Update.begin(UPDATE_SIZE_UNKNOWN); }
    else if (u.status == UPLOAD_FILE_WRITE) {
      Update.write(u.buf, u.currentSize); fichier.suite(u.buf, u.currentSize);
      const int total = srv.clientContentLength();                     // taille de l'envoi (le fichier + quelques en-têtes)
      if (total > 0) progression(min(99LL, u.totalSize * 100LL / total));
    }
    else if (u.status == UPLOAD_FILE_END) {                            // la signature d'abord : rien ne démarre avant
      const Origine o = fichier.fin(CARTE_NOM);
      JRN.printf("fichier reçu : %s %s, %s\n", fichier.carte.c_str(), fichier.version.c_str(), o == ORIGINE_VERIFIEE ? "signature valable" : "REFUSÉ");
      if (o != ORIGINE_VERIFIEE) { Update.abort(); envoiRefus = o == ORIGINE_FAUSSE && fichier.carte.length() && fichier.carte != CARTE_NOM ? "CARTE" : "SIGNATURE"; }
      else if (Update.end(true)) { envoiBon = true; prefs.putUChar("m_orig", o); prefs.putString("m_orig_v", fichier.version); progressionFin(true); }
    }
    else if (u.status == UPLOAD_FILE_ABORTED) { Update.abort(); fichier.fermer(); majEnCours = false; progressionFin(false); }
  });
  srv.onNotFound(portail);
  srv.begin();
  srvOn = true;
}

void paDemarrer() {
#if PA_ACTIF
  WiFi.softAP(nomWifi().c_str(), X.mdp.c_str(), canalMaison(), 0, 4); radioPuissance();
  delay(100);
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 4, 2)
  WiFi.AP.enableDhcpCaptivePortal();                                 // option DHCP 114 : le téléphone ouvre la page dès la connexion
#endif
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());
  if (!reseauConfigure()) MDNS.begin(nomReseau().c_str());                    // avec le WiFi maison, reseau.h le lance déjà
  paOn = true; tDernierUsage = millis();
  if (batterieExterne()) WiFi.setSleep(false);
#endif
  if (paOn || reseauConfigure()) demarrerServeur();
  if (paOn && !reseauConfigure()) MDNS.addService("http", "tcp", 80);
}

void paArreter() {
  if (!paOn) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
  paOn = false;
  if (!reseauConfigure()) { srv.stop(); srvOn = false; MDNS.end(); WiFi.mode(WIFI_OFF); }
  JRN.printf("point d'accès coupé, %u ko libres\n", (unsigned)(ESP.getFreeHeap() / 1024));
}

void appliPause(bool oui) {                                               // pendant une mise à jour en ligne : plus personne à la porte
  if (!srvOn || oui == srvPause) return;
  srvPause = oui; if (oui) srv.stop(); else srv.begin();
}
// Réserve rendue quand une allocation échoue : la carte finit sa réponse au lieu de redémarrer.
static void* reserveMem = nullptr;
void reservePoser() { reserveMem = malloc(4096); }                     // dès le démarrage, avant le WiFi
// La bibliothèque laisse le WiFi empiler 32 paquets de 1,6 ko dans chaque sens : plus que toute la mémoire libre. outils_build/page_gz.py fait passer l'appel ici.
extern "C" esp_err_t __real_esp_wifi_init(const wifi_init_config_t* c);
extern "C" esp_err_t __wrap_esp_wifi_init(const wifi_init_config_t* c) {
  wifi_init_config_t d = *c; d.dynamic_tx_buf_num = min<int>(d.dynamic_tx_buf_num, 8); d.dynamic_rx_buf_num = min<int>(d.dynamic_rx_buf_num, 10); return __real_esp_wifi_init(&d);
}
static void reserveReprendre() {
  static bool pose = false; if (!pose) { pose = true; std::set_new_handler([] { if (reserveMem) { free(reserveMem); reserveMem = nullptr; } else std::set_new_handler(nullptr); }); }
  static uint32_t t = 0; if (reserveMem || millis() - t < 2000) return;
  t = millis(); if (ESP.getMaxAllocHeap() > 16000) { reserveMem = malloc(4096); if (reserveMem) pose = false; }
}
// Relié à la box, le WiFi de la créature ne sert que de secours : coupé après W.paDuree minutes sans téléphone, rouvert si la box ne répond plus.
static void paSecours() {
  static uint32_t tBox = 0; static bool relie = false;
  if (!reseauConfigure()) return;
  if (reseauConnecte()) { tBox = millis(); relie = true; if (paOn && !W.paTjrs && !X.affiche && millis() - tDernierUsage > W.paDuree * 60000UL) { paArreter(); if (batterieExterne()) WiFi.setSleep(false); } }
  else if (!paOn && relie && !M.enCours && millis() - tBox > 60000) { JRN.println("box perdue : WiFi de la creature rouvert"); paDemarrer(); }
}
// Un envoi sans réponse (téléphone parti, Home Assistant sur un WiFi trop faible) est refait 12 fois, plusieurs minutes, et garde 6 Ko. On l'abandonne
// après 3 essais, 2 si la mémoire manque. Seulement les échanges déjà terminés de notre côté (plus aucune fonction ne les suit : callback_arg vide).
static void envoisMorts() {
  static uint32_t t = 0; if (millis() - t < 1000) return;
  t = millis(); const int essais = ESP.getFreeHeap() < 24000 ? 2 : 3; int n = 0;
  LOCK_TCPIP_CORE();
  for (tcp_pcb* p = tcp_active_pcbs; p && n < 16;) {
    if (!p->callback_arg && p->nrtx >= essais && (p->state == FIN_WAIT_1 || p->state == CLOSING || p->state == LAST_ACK)) { tcp_abort(p); n++; p = tcp_active_pcbs; }
    else p = p->next;
  }
  UNLOCK_TCPIP_CORE();
  if (n) JRN.printf("%d envoi(s) sans reponse abandonne(s), %u ko libres\n", n, (unsigned)(ESP.getFreeHeap() / 1024));
}
void paBoucle() {
  paSecours();
  if (tRedemarrer && millis() - tRedemarrer > 1500) ESP.restart();
  if (paOn) {
    dns.processNextRequest();
    if (WiFi.softAPgetStationNum() > 0) tDernierUsage = millis();
    if (!batterieExterne() && !W.paTjrs && millis() - tDernierUsage > W.paDuree * 60000UL) paArreter();
  }
  // Liaison faible : ce qui n'est pas encore parti occupe la mémoire. Le téléphone suivant attend un instant (5 s en général) plutôt que de l'épuiser.
  static uint32_t tServi = 0; reserveReprendre(); envoisMorts();
  const uint32_t libre = ESP.getFreeHeap(); const bool attendu = millis() - tServi > 5000;
  if (srvOn && !srvPause && libre > (attendu ? 11000 : 20000) && ESP.getMaxAllocHeap() > (attendu ? 2500 : 4000)) { tServi = millis(); srv.handleClient(); }
}
