// Mise à jour en ligne depuis GitHub Releases (WiFi maison nécessaire).
// Chaque version publiée porte, en fichiers joints :
//   gloweyes.json                {"version": "1.4", "notes": "…", "sig": {"<carte>": "<signature>"}}
//   gloweyes-<carte>.json        même contenu, lu une seule fois par jour et par appareil : son nombre de téléchargements
//                                dit combien de créatures sont en service. Aucun identifiant n'est envoyé.
//   gloweyes-<carte>.bin         un firmware par carte (supermini, xiao_c3, xiao_s3, esp32)
// Les liens « releases/latest/download/… » de GitHub pointent toujours sur la dernière version.
// Fabriqués par le workflow .github/workflows/publier.yml à chaque étiquette vX.Y poussée.
// Le renne vérifie une fois par jour ; l'installation se lance depuis l'appli ou depuis Home Assistant,
// ou toute seule si l'interrupteur « Mise à jour automatique » est allumé (majauto.h).
#pragma once
#include <esp_http_client.h>
#include <esp_https_ota.h>
#include <esp_crt_bundle.h>
#include <esp_ota_ops.h>
#include "majauto.h"
#include "signature.h"      // origine des versions publiées

#define URL_DEPOT "https://github.com/" DEPOT_GITHUB "/releases/latest/download/"

struct { String derniere, notes, erreur, signature; bool demandee = false, enCours = false, autoOn = false, autoOk = true; uint32_t tVerif = 0, tAuto = 0, tAppli = 0; uint8_t canal = 0; uint8_t neuf = 0; } M;      // demandé par l'appli : 1 remise à neuf (réglages effacés une fois la version installée), 2 réparation (réglages gardés)

uint8_t majCanal();                                                     // licence.h : 0 GitHub (gratuite), 1 GlowEyes+, 2 PRO, 3 essai (3dprintmyidea.fr)
String majAdresse(uint8_t canal, bool programme);
bool majBloquee();                                                      // essai en cours : la version gratuite attend dans l'autre moitié de la mémoire

void etatMaj();
void majDemander() { M.demandee = true; }
void remiseAZero();                                                     // acces.h
void majNeuf(uint8_t n) { M.neuf = n; M.demandee = true; }

static int compareVersions(const String& a, const String& b) {   // "1.10" > "1.9"
  int i = 0, j = 0;
  while (i < (int)a.length() || j < (int)b.length()) {
    long x = 0, y = 0;
    while (i < (int)a.length() && isDigit(a[i])) x = x * 10 + (a[i++] - '0');
    while (j < (int)b.length() && isDigit(b[j])) y = y * 10 + (b[j++] - '0');
    if (x != y) return x < y ? -1 : 1;
    i++; j++;
  }
  return 0;
}

bool majDisponible() { return M.derniere.length() && compareVersions(M.derniere, VERSION_RENNE) > 0; }

void remplirMaj(JsonObject d) {
  d["installed_version"] = VERSION_RENNE;
  d["latest_version"] = M.derniere.length() ? M.derniere : String(VERSION_RENNE);
  d["title"] = nomAppareil(); d["release_url"] = "https://github.com/" DEPOT_GITHUB "/releases/latest";
  d["release_summary"] = M.notes.substring(0, 250);
  d["in_progress"] = M.enCours;
}

static esp_http_client_config_t configHTTP(const char* url) {
  esp_http_client_config_t c = {};
  c.url = url; c.crt_bundle_attach = esp_crt_bundle_attach;
  c.buffer_size = 6144; c.buffer_size_tx = 4096;          // GitHub redirige vers des adresses de ~1 500 caractères
  c.timeout_ms = 10000; c.max_redirection_count = 5; c.keep_alive_enable = true;
  return c;
}

// La connexion sécurisée à GitHub demande ≈ 45 ko d'un seul tenant : sur le C3, le sprite des yeux (57 ko) les prend.
// On le rend le temps de l'échange (les yeux restent figés une ou deux secondes), puis on le recrée.
void memoireRendre();                                                   // tables des yeux de GlowEyes+, refaites ensuite toutes seules
void yeuxSomnoler(bool oui);                                             // acces.h : paupières fermées pendant l'échange, l'image se fige sans que ça se voie
static void spriteLiberer() { memoireRendre(); communFin(); img.deleteSprite(); }
static void spriteRendre() {
  if (img.getBuffer()) return;
  for (int h : {240, 120, 80, 60, 40}) if (h <= BANDE && img.createSprite(240, h)) { BANDE = h; return; }
}
static String memoire() {
  return String(ESP.getFreeHeap() / 1024) + " ko libres, bloc " + String(heap_caps_get_largest_free_block(MALLOC_CAP_8BIT) / 1024) + " ko";
}
static bool dnsGitHub() {                                   // le renne trouve-t-il GitHub ? (sinon : problème de DNS, pas de connexion)
  IPAddress ip;
  return WiFi.hostByName("github.com", ip) && ip != IPAddress(0, 0, 0, 0) && ip != WiFi.softAPIP();
}

static esp_err_t surDonnees(esp_http_client_event_t* e) {
  String* s = (String*)e->user_data;
  if (e->event_id == HTTP_EVENT_ON_CONNECTED) *s = "";    // nouvelle connexion (redirection) : on repart de zéro
  else if (e->event_id == HTTP_EVENT_ON_DATA && s->length() < 4096) s->concat((const char*)e->data, e->data_len);
  return ESP_OK;
}

static uint32_t jourUTC() { return heureConnue() ? time(nullptr) / 86400 : 0; }

bool majVerifier(bool compte = false, int voulu = -1) {
  const uint8_t canal = voulu < 0 ? majCanal() : voulu; if (canal) compte = false;
  if (!strlen(DEPOT_GITHUB)) { M.erreur = "pas de dépôt"; return false; }
  if (!reseauConnecte()) { M.erreur = "pas d'Internet (WiFi maison)"; return false; }
  if (!canal && !dnsGitHub()) { M.erreur = "github.com introuvable (DNS)"; Serial.println(M.erreur); return false; }
  String corps;
  const String url = canal ? majAdresse(canal, false) : String(compte ? URL_DEPOT "gloweyes-" CARTE_NOM ".json" : URL_DEPOT "gloweyes.json");
  esp_http_client_config_t c = configHTTP(url.c_str()); c.user_agent = "GlowEyes";
  c.event_handler = surDonnees; c.user_data = &corps; if (canal) { c.buffer_size = 2048; c.buffer_size_tx = 1024; }      // le site répond directement
  yeuxSomnoler(true); spriteLiberer();
  const String mem = memoire();
  esp_http_client_handle_t h = esp_http_client_init(&c);
  esp_err_t r = esp_http_client_perform(h);
  int st = esp_http_client_get_status_code(h);
  esp_http_client_cleanup(h);
  spriteRendre(); yeuxSomnoler(false);
  if (compte && r == ESP_OK && st == 404) return majVerifier();              // version publiée sans ce fichier
  if (r != ESP_OK || st != 200) {
    M.erreur = r != ESP_OK ? String(esp_err_to_name(r)) + " (" + mem + ")" : (canal ? "3dprintmyidea.fr " : "GitHub ") + String(st);
    Serial.printf("vérification : %s\n", M.erreur.c_str()); return false;
  }
  JsonDocument d;
  if (deserializeJson(d, corps)) { M.erreur = "gloweyes.json illisible"; return false; }
  M.canal = canal; M.derniere = d["version"] | ""; M.notes = d["notes"] | ""; M.erreur = ""; M.autoOk = d["auto"] | true; M.signature = d["sig"][CARTE_NOM] | "";   // "auto": false : version à installer à la main
  if (compte) prefs.putUInt("m_jour", jourUTC());
  if (majDisponible() && jourUTC() && prefs.getString("m_vue", "") != M.derniere) {    // nouvelle version : le délai part d'aujourd'hui
    prefs.putString("m_vue", M.derniere); prefs.putUInt("m_vue_j", jourUTC()); prefs.putUChar("m_ess", 0); prefs.remove("m_ess_j");
  }
  Serial.printf("dernière version : %s (installée %s)\n", M.derniere.c_str(), VERSION_RENNE);
  etatMaj();
  return true;
}

void appliPause(bool oui);                                              // web.h
// Toute la mémoire et toute la radio pour le téléchargement : les téléphones qui interrogent l'appli pendant ce temps rempliraient la
// mémoire de connexions en attente, et le WiFi n'aurait plus de quoi recevoir (bloqué à 2 % le 30/12/2026).
// Les tables des yeux (21 ko) sont prêtées en plus sur le C3, qui n'a pas de mémoire externe. Elles ne se reprennent pas : un échec finit par un redémarrage.
static bool tablesPretees = false;
void tablesPreter();                                                    // main.cpp
static void toutPourLaMaj(bool oui) {
  appliPause(oui); if (oui) mqtt.disconnect();
  WiFi.setSleep(!oui && !W.batExt);
}

void majTitre();                                                        // licence.h : ce que les yeux annoncent
void majInstaller(bool autom = false) {
  if (majBloquee()) { M.erreur = "essai en cours"; return; }
  if (!reseauConnecte()) { M.erreur = "pas d'Internet (WiFi maison)"; return; }
  const bool muet = autom && !yeuxVisibles();                          // yeux éteints : on n'éclaire pas la pièce
  M.enCours = true; etatMaj(); mqtt.loop();
  if (!muet) { majTitre(); progressionDebut(); }                       // les yeux montrent ce qui arrive et l'avancement
  const String url = M.canal ? majAdresse(M.canal, true) : String(URL_DEPOT "gloweyes-" CARTE_NOM ".bin");
  esp_http_client_config_t c = configHTTP(url.c_str()); c.user_agent = "GlowEyes";
  c.timeout_ms = 20000; if (M.canal) { c.buffer_size = 2048; c.buffer_size_tx = 1024; }              // le site répond directement : 11 ko de moins qu'avec GitHub
  esp_https_ota_config_t o = {};
  o.http_config = &c;
  Serial.println("mise à jour en ligne…");
  spriteLiberer(); toutPourLaMaj(true); tablesPreter();
  bool refus = false; const String mem = memoire(); uint32_t bas = ESP.getFreeHeap(), palier = 0, tPalier = millis(); bool lent = false;
  esp_https_ota_handle_t h = nullptr;
  esp_err_t r = esp_https_ota_begin(&o, &h);
  if (r == ESP_OK) {
    const int total = esp_https_ota_get_image_size(h);
    while ((r = esp_https_ota_perform(h)) == ESP_ERR_HTTPS_OTA_IN_PROGRESS) {
      const uint32_t lu = esp_https_ota_get_image_len_read(h); bas = min<uint32_t>(bas, ESP.getFreeHeap());
      if (total > 0 && !muet) progression(min(99LL, lu * 100LL / total));
      if (lu - palier >= 32768) { palier = lu; tPalier = millis(); }
      else if (millis() - tPalier > 40000) { lent = true; r = ESP_ERR_TIMEOUT; break; }              // au compte-gouttes : on arrête et on recommence
    }
    if (r == ESP_OK && !esp_https_ota_is_complete_data_received(h)) r = ESP_FAIL;
    if (r == ESP_OK) {                                                 // l'origine d'abord : rien ne démarre avant
      uint8_t sha[32];
      const bool lu = empreinteFlash(esp_ota_get_next_update_partition(nullptr), esp_https_ota_get_image_len_read(h), sha);
      const Origine o = lu ? origineVerifier(CARTE_NOM, M.derniere, sha, M.signature) : ORIGINE_FAUSSE;
      Serial.printf("origine : %s\n", o == ORIGINE_VERIFIEE ? "signature valable" : o == ORIGINE_SANS_SIGNATURE ? "pas de signature" : "signature FAUSSE");
      refus = o != ORIGINE_VERIFIEE && (autom || M.canal || SIGNATURE_EXIGEE);
      if (refus) r = ESP_FAIL;
      else { prefs.putUChar("m_orig", o); prefs.putString("m_orig_v", M.derniere); }
    }
    if (r == ESP_OK) r = esp_https_ota_finish(h); else esp_https_ota_abort(h);
  }
  if (r == ESP_OK) { prefs.putUShort("m_bas", bas / 1024); Serial.println("mise à jour OK, redémarrage"); if (!muet) progressionFin(true); if (M.neuf == 1) remiseAZero(); ESP.restart(); }
  toutPourLaMaj(false); spriteRendre();
  M.erreur = lent ? "connexion trop lente, " + String(palier / 1024) + " ko reçus, " + String(bas / 1024) + " ko libres" : refus ? String("version ") + M.derniere + " refusée : signature absente ou fausse" : String(langue == 2 ? "connection lost, nothing was changed. Try again (" : "connexion perdue, rien n'a été changé. Réessaie (") + esp_err_to_name(r) + ", " + mem + ")";
  M.enCours = false; etatMaj();
  Serial.printf("mise à jour : échec %s\n", M.erreur.c_str());
  progressionRaison(refus ? (langue == 2 ? "invalid file" : "fichier non valable") : lent ? (langue == 2 ? "WiFi too slow" : "WiFi trop lent") : (langue == 2 ? "connection lost" : "connexion perdue"));
  if (tablesPretees) {                                                 // la mémoire prêtée ne revient qu'au redémarrage ; le message est gardé pour l'appli
    if (!muet) progressionFin(false, false);
    prefs.putString("m_err", M.erreur); sauver(); delay(300); ESP.restart();
  }
  if (!muet) progressionFin(false);
}

// Une version neuve n'est gardée qu'après avoir fait ses preuves : si elle plante avant, la carte revient seule à la précédente.
extern "C" bool verifyRollbackLater() { return true; }
void versionConfirmee() { static bool fait = false; if (!fait) { fait = true; esp_ota_mark_app_valid_cancel_rollback(); } }

uint8_t majOrigine() { return prefs.getString("m_orig_v", "") == VERSION_RENNE ? prefs.getUChar("m_orig", 0) : 0; }   // de la version en service
void majAutoCharger() {
  M.autoOn = prefs.getBool("m_auto", false);
  if (prefs.isKey("m_err")) { M.erreur = prefs.getString("m_err", ""); prefs.remove("m_err"); }
}
void majAutoRegler(bool on) { M.autoOn = on; prefs.putBool("m_auto", on); }

static void majAuto() {                                                // appelée une fois par minute
  if (!M.autoOn || !M.autoOk || !majDisponible() || !reseauConnecte()) return;
  const uint32_t j = jourUTC(), ms = millis();
  if (!autoPermis(j, prefs.getUInt("m_vue_j", 0), prefs.getUInt("m_ess_j", 0), prefs.getUChar("m_ess", 0))) return;
  const time_t s = time(nullptr); tm h; localtime_r(&s, &h);
  if (!autoCalme(yeuxVisibles(), ms / 1000, h.tm_hour, M.tAppli ? (ms - M.tAppli) / 1000 : 86400)) return;
  const String v = M.derniere;
  if (!majVerifier() || !M.autoOk || M.derniere != v || !majDisponible() || !M.signature.length()) return;   // retirée, remplacée ou non signée
  prefs.putUInt("m_ess_j", j); prefs.putUChar("m_ess", prefs.getUChar("m_ess", 0) + 1);
  Serial.printf("mise à jour automatique : %s\n", v.c_str());
  majInstaller(true);
}

// Une connexion sécurisée prend 40 ko, l'image des yeux en rend 29 : il en faut 26 de libres avant. Appli ouverte : on attend, 10 min au plus.
static bool memoirePrete() { return ESP.getFreeHeap() > 26000; }
static bool momentCalme() { return memoirePrete() && (!M.tAppli || millis() - M.tAppli > 5000 || millis() > 600000); }
void majBoucle() {
  if (millis() > 30000) versionConfirmee();
  if (M.demandee) {
    M.demandee = false;
    if (!M.neuf) majInstaller();
    else if (majBloquee()) M.erreur = "essai en cours";
    else if (majVerifier()) { if (compareVersions(M.derniere, VERSION_RENNE) >= 0) majInstaller(); else if (M.neuf == 1) remiseAZero(); else M.erreur = "version d'atelier, en avance"; }      // jamais de retour en arrière
    M.neuf = 0; return;                                            // raté : rien n'est effacé, l'appli dit pourquoi
  }
  const uint32_t t = millis();
  if (majBloquee() || !reseauConnecte() || !memoirePrete() || t < 60000 || (!heureConnue() && t < 180000)) return;
  if (M.tVerif == 0 || t - M.tVerif > 86400000UL) { M.tVerif = t | 1; majVerifier(autoCompter(jourUTC(), prefs.getUInt("m_jour", 0))); }
  if (t - M.tAuto > 60000) { M.tAuto = t; majAuto(); }
}
