// Les trois versions de GlowEyes, et ce qui fait passer de l'une à l'autre. Inclus par toutes, après maj.h.
//   0  gratuite    sur GitHub. Ne contient aucun code de GlowEyes+ ni de PRO : elle sait seulement reconnaître une clé.
//   1  GlowEyes+   donnée par 3dprintmyidea.fr aux appareils qui ont une licence
//   2  PRO         donnée par 3dprintmyidea.fr aux appareils qui ont une licence PRO
// L'appli montre le numéro de l'appareil (tiré de la puce). Une clé est la signature ECDSA P-256 de « GlowEyes-pack|<licence>|<numéro> » :
// elle ne vaut que pour cette carte et survit aux mises à jour comme à la remise à zéro. Une clé posée sur une version plus petite fait
// télécharger la bonne, contrôlée comme toute mise à jour (signature.h) ; les réglages restent.
// L'essai de 30 minutes est un programme à part (VERSION_ESSAI). La version gratuite reste dans l'autre moitié de la mémoire : au bout du temps,
// l'appareil redémarre dessus sans rien télécharger, puis efface l'essai. GlowEyes+ complet ne quitte donc le site qu'avec une licence.
#pragma once
#include <esp_ota_ops.h>
#ifndef VERSION_ESSAI
#define VERSION_ESSAI 0
#endif
#include <bootloader_random.h>
#include "cle_licences.h"      // clé publique du site : ne vaut que pour les licences, jamais pour une mise à jour
#define SITE_API "https://3dprintmyidea.fr/wp-json/mpi-gloweyes/v1/"
static const char* const LICENCES[2] = {"creature", "pro"};            // noms signés : GlowEyes+, PRO
static const char* const LIC_CLE[2] = {"pack_cle", "pro_cle"}; static const char* const LIC_RET[2] = {"pack_ret", "pro_ret"};
constexpr uint16_t ESSAI_S = 1800; static uint16_t essaiVu = 0; static bool essaiEnCours = false;      // essai gratuit : une fois par appareil, yeux allumés seulement
static bool licBonne[2] = {}; static uint8_t licRet[2] = {};           // clé valable ; 1 retirée, 2 transférée : dit par le site, la clé reste en mémoire
static bool licDemandee = false; static uint32_t tLic = 0;
static struct { bool voulu = false, essai = false; uint32_t quand = 0; String erreur; } ED;             // changement de version demandé
uint8_t suiviOk = 0;                                                   // statistiques : 0 jamais demandé, 1 accepté, 2 refusé
void packEtat();                                                       // selon la version : ouvre ou ferme les options

String packNumero() {                                                  // 48 bits de la puce en base 32 (sans I, L, O, U) : XXXXX-XXXXX
  static String n; if (n.length()) return n;
  uint8_t m[6] = {}; esp_read_mac(m, ESP_MAC_WIFI_STA); uint64_t v = 0; for (uint8_t o : m) v = v << 8 | o;
  for (int i = 9; i >= 0; i--) { n += "0123456789ABCDEFGHJKMNPQRSTVWXYZ"[v >> (5 * i) & 31]; if (i == 5) n += '-'; }
  return n;
}
static String clePropre(const String& cle) {                            // copiée d'un message : espaces et retours oubliés
  String c; for (char k : cle) if (isalnum(k) || k == '+' || k == '/') c += k;
  return c;
}
static bool cleValable(const String& cle, const char* licence) {
  String c = clePropre(cle); while (c.length() % 4) c += '=';
  uint8_t s[80], h[32]; size_t ns = 0;
  if (c.length() < 80 || mbedtls_base64_decode(s, sizeof s, &ns, (const uint8_t*)c.c_str(), c.length())) return false;
  const String m = String("GlowEyes-pack|") + licence + "|" + packNumero();
  if (mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), (const uint8_t*)m.c_str(), m.length(), h)) return false;
  const char* pems[sizeof CLES_PUBLIQUES / sizeof *CLES_PUBLIQUES + 1]; int np = 0; for (const char* pem : CLES_PUBLIQUES) pems[np++] = pem;
  pems[np++] = CLE_LICENCES;
  for (int i = 0; i < np; i++) {
    mbedtls_pk_context k; mbedtls_pk_init(&k);
    const bool ok = mbedtls_pk_parse_public_key(&k, (const uint8_t*)pems[i], strlen(pems[i]) + 1) == 0 && mbedtls_pk_verify(&k, MBEDTLS_MD_SHA256, h, sizeof h, s, ns) == 0;
    mbedtls_pk_free(&k);
    if (ok) return true;
  }
  return false;
}
static uint8_t licRang() { return licBonne[1] ? 2 : licBonne[0] ? 1 : 0; }                            // version payée
uint8_t editionVoulue() { return max<uint8_t>(licRang(), essaiEnCours); }                              // options ouvertes
static bool licAttente() { return licRang() > (VERSION_ESSAI ? 0 : EDITION) || ED.essai; }
bool majBloquee() { return VERSION_ESSAI && essaiEnCours && !licRang(); }                              // une mise à jour écraserait la version gratuite, qui attend la fin de l'essai
static void editionDemander(uint32_t dans) { if (licAttente() && strlen(DEPOT_GITHUB)) { ED.voulu = true; ED.quand = millis() + dans; ED.erreur = ""; } }

void licenceCharger() {
  suiviOk = prefs.getUChar("suivi", 0);
  for (int i = 0; i < 2; i++) { licRet[i] = prefs.getUChar(LIC_RET[i], 0); licBonne[i] = !licRet[i] && prefs.isKey(LIC_CLE[i]) && cleValable(prefs.getString(LIC_CLE[i], ""), LICENCES[i]); }
  essaiVu = prefs.getUShort("pack_essai", 0);
  essaiEnCours = VERSION_ESSAI && !licBonne[0] && !licBonne[1] && !licRet[0] && essaiVu && essaiVu < ESSAI_S;
  if (EDITION && prefs.isKey("pack_fin")) prefs.remove("pack_fin");
  if (!licAttente() && prefs.isKey("ed_ess")) prefs.remove("ed_ess");
  const uint8_t n = prefs.getUChar("ed_ess", 0); editionDemander(n <= 3 ? 45000 : min<uint32_t>(n - 3, 12) * 300000UL);                                              // clé là, mais version plus petite (remise par USB, coupure) : on reprend
}
bool licenceActiver(const String& cle) {                                // la clé dit elle-même quelle licence elle ouvre
  for (int i = 1; i >= 0; i--) if (cleValable(cle, LICENCES[i])) {
    prefs.putString(LIC_CLE[i], clePropre(cle)); licBonne[i] = true; essaiEnCours = false;
    if (licRet[i]) { licRet[i] = 0; prefs.remove(LIC_RET[i]); licDemandee = true; }
    packEtat(); editionDemander(1500);
    return true;
  }
  return false;
}
// Où trouver la version qui convient : GitHub pour la gratuite, le site pour les autres, avec la clé de l'appareil.
enum : uint8_t { CANAL_GITHUB, CANAL_PLUS, CANAL_PRO, CANAL_ESSAI };
uint8_t majCanal() { return ED.essai ? CANAL_ESSAI : licRang(); }
static String cleUrl(const String& c) { String s; for (char k : c) if (k == '+') s += "%2B"; else if (k == '/') s += "%2F"; else s += k; return s; }
String majAdresse(uint8_t canal, bool programme) {
  const String fin = String(CARTE_NOM) + "&ed=" + (canal == CANAL_PRO ? "pro" : canal == CANAL_ESSAI ? "essai" : "plus") + "&t=" + String(esp_random(), HEX);
  if (!programme) return SITE_API "edition?carte=" + fin;
  if (canal == CANAL_ESSAI) return SITE_API "firmware?n=" + packNumero() + "&carte=" + fin;
  const int i = canal == CANAL_PRO || !licBonne[0] ? 1 : 0;                    // une licence PRO donne aussi droit à GlowEyes+
  return SITE_API "firmware?n=" + packNumero() + "&carte=" + fin + "&cle=" + cleUrl(prefs.getString(LIC_CLE[i], ""));
}
static uint8_t edTour = 1;                                              // tentative en cours
void majTitre() {
  const bool en = langue == 2;
  progressionTexte(M.neuf ? (M.neuf == 2 ? (en ? "Repair" : "Installation") : en ? "Fresh start" : "Comme neuf") : M.canal == CANAL_ESSAI ? (en ? "Free trial" : "Essai gratuit") : !licAttente() ? (en ? "New version" : "Nouvelle version") : M.canal == CANAL_PRO ? "GlowEyes PRO" : "GlowEyes+",
                   M.derniere.length() ? "version " + M.derniere : String(), licAttente() ? edTour : 1);
}
static void editionChanger() {
  ED.voulu = false; if (!licAttente()) return;
  const uint8_t n = min<int>(prefs.getUChar("ed_ess", 0) + 1, 200); if (!ED.essai) prefs.putUChar("ed_ess", n);      // avant : un échec peut redémarrer l'appareil
  const uint8_t k = majCanal(); const bool essai = ED.essai;
  for (int i = 0; i < (essai ? 2 : 1); i++) {
    if (i) delay(3000);
    edTour = essai ? i + 1 : n;
    if (!majVerifier(false, k)) { ED.erreur = M.erreur; continue; }
    if (essai && !essaiVu) prefs.putUShort("pack_essai", 1);           // la version téléchargée démarre dans l'essai
    majInstaller();                                                    // redémarre si tout va bien
    ED.erreur = M.erreur; if (essai && !essaiVu) prefs.remove("pack_essai");
  }
  ED.essai = false; M.derniere = ""; M.canal = 0; M.erreur = "";
  Serial.printf("changement de version : %s\n", ED.erreur.c_str());
  if (!licAttente()) return;
  // échec : un redémarrage rend une mémoire neuve, et la demande repart toute seule (licenceCharger). Trois fois au plus, puis de plus en plus rarement.
  if (n <= 3) { sauver(); delay(300); ESP.restart(); }
  const String e = ED.erreur; editionDemander(min<uint32_t>(n - 3, 12) * 300000UL); ED.erreur = e;
}

// Fin de l'essai : retour sur la version gratuite, restée dans l'autre moitié de la mémoire, qui efface ensuite celle-ci.
static void essaiFinir() {
  if (!VERSION_ESSAI || licRang() || M.enCours) return;
  const esp_partition_t* p = esp_ota_get_next_update_partition(nullptr); prefs.putBool("pack_fin", true);
  const esp_err_t r = p ? esp_ota_set_boot_partition(p) : ESP_ERR_NOT_FOUND; Serial.printf("fin de l'essai : %s\n", esp_err_to_name(r));
  if (r != ESP_OK) { prefs.remove("pack_fin"); return; }               // pas de version gratuite en face : les options restent fermées ici
  sauver(); delay(300); ESP.restart();
}
static int essaiReste = -1;                                            // Ko à effacer, 0 fini, -1 rien à faire
static void essaiEffacer() {                                            // par petits morceaux : les yeux ne s'arrêtent pas. Coupure : reprend au démarrage suivant
  static uint32_t pos = 0, avant = 0; static bool voulu = !EDITION && prefs.getBool("pack_fin", false);
  if (!voulu || millis() < 30000 || millis() - avant < 80) return;
  const esp_partition_t* p = esp_ota_get_next_update_partition(nullptr); avant = millis(); if (!p) return;
  if (pos < p->size) {
    if (esp_partition_erase_range(p, pos, 4096) == ESP_OK) pos += 4096; else avant += 5000;
    essaiReste = (p->size - pos) / 1024; if (pos < p->size) return;
  }
  voulu = false; prefs.remove("pack_fin"); Serial.println("essai effacé");
}

// Licence encore en service ? Demandé au site au démarrage, une fois par jour et quand l'appli s'ouvre. Seule une réponse claire ferme ou
// rouvre les options : sans internet, site en panne ou numéro inconnu du site (clé faite à l'atelier), rien ne change.
static esp_err_t siteDemander(const String& url, const String* corps, String& recu, int& st) {
  esp_http_client_config_t c = configHTTP(url.c_str()); c.buffer_size = 2048; c.buffer_size_tx = 1024; c.event_handler = surDonnees; c.user_data = &recu; c.user_agent = "GlowEyes";
  if (corps) c.method = HTTP_METHOD_POST;
  yeuxSomnoler(true); spriteLiberer();
  esp_http_client_handle_t h = esp_http_client_init(&c); if (corps) esp_http_client_set_post_field(h, corps->c_str(), corps->length());
  const esp_err_t r = esp_http_client_perform(h); st = esp_http_client_get_status_code(h); esp_http_client_cleanup(h);
  spriteRendre(); yeuxSomnoler(false);
  return r;
}
static bool licenceVerifier() {
  String recu; int st = 0; const esp_err_t r = siteDemander(SITE_API "licence?n=" + packNumero(), nullptr, recu, st);
  JsonDocument d; if (r != ESP_OK || st != 200 || deserializeJson(d, recu)) { Serial.printf("licence : pas de réponse (%s, %d)\n", esp_err_to_name(r), st); return false; }
  bool change = false;
  for (int i = 0; i < 2; i++) {
    const char* e = i ? (d["pro"]["etat"] | "") : (d["etat"] | ""); const uint8_t v = !strcmp(e, "retiree") ? 1 : !strcmp(e, "transferee") ? 2 : 0;
    Serial.printf("licence %s : %s\n", LICENCES[i], *e ? e : "aucune");
    if (!prefs.isKey(LIC_CLE[i])) continue;
    if (v && v != licRet[i]) { licRet[i] = v; prefs.putUChar(LIC_RET[i], v); licBonne[i] = false; change = true; }
    else if (!v && licRet[i] && !strcmp(e, "prete")) { licRet[i] = 0; prefs.remove(LIC_RET[i]); licBonne[i] = cleValable(prefs.getString(LIC_CLE[i], ""), LICENCES[i]); change = true; }
  }
  if (change) { packEtat(); editionDemander(3000); }
  return true;
}
// Version, carte et créature envoyées par l'appareil lui-même, à l'allumage puis une fois par jour, seulement après un oui dans l'appli.
static uint32_t tSuivi = 0;
void suiviRegler(bool ok) { suiviOk = ok ? 1 : 2; prefs.putUChar("suivi", suiviOk); tSuivi = 0; }
static bool suiviEnvoyer() {
  String recu; int st = 0; const String corps = "n=" + packNumero() + "&v=" VERSION_RENNE "&carte=" CARTE_NOM "&creature=" + String(cre().nom)
    + "&l=" + (langue == 2 ? "en" : "fr") + "&e=" + String(EDITION) + "&d=" + String(essaiEnCours ? 1 : editionVoulue() ? 3 : essaiVu ? 2 : 0);
  const esp_err_t r = siteDemander(SITE_API "appareil", &corps, recu, st); Serial.printf("suivi : %s, %d\n", esp_err_to_name(r), st);
  return r == ESP_OK && (st == 200 || st == 204);
}
void licenceBoucle() {
  if (M.enCours) return;
  essaiEffacer();
  if (!reseauConnecte()) return;
  const uint32_t t = millis();
  if (ED.voulu && (int32_t)(t - ED.quand) >= 0) { editionChanger(); return; }
  const bool cle = prefs.isKey(LIC_CLE[0]) || prefs.isKey(LIC_CLE[1]);
  if (cle && !essaiEnCours && (licDemandee || (t > 40000 && liaisonPrete() && momentCalme() && (!tLic || (int32_t)(t - tLic) >= 0)))) { licDemandee = false; tLic = (t + (licenceVerifier() ? 86400000UL : 3600000UL)) | 1; return; }
  licDemandee = false;
  if (suiviOk == 1 && t > 70000 && liaisonPrete() && momentCalme() && (!tSuivi || (int32_t)(t - tSuivi) >= 0)) tSuivi = (t + (suiviEnvoyer() ? 86400000UL : 3600000UL)) | 1;
}
bool essaiCommencer() {                                                 // télécharge la version d'essai : le temps part à son démarrage
  if (editionVoulue() || licRet[0] || essaiVu >= ESSAI_S || VERSION_ESSAI || !reseauConnecte() || !strlen(DEPOT_GITHUB)) return false;
  ED.essai = true; editionDemander(1500); return true;
}
void remplirLicence(JsonObject d) {
  d["num"] = packNumero(); d["edition"] = EDITION; d["voulue"] = editionVoulue(); d["attente"] = licAttente();
  const uint8_t n = licAttente() ? prefs.getUChar("ed_ess", 0) : 0; const esp_reset_reason_t r = esp_reset_reason();      // tentatives déjà faites, la prochaine, et ce qui a arrêté la dernière
  d["erreur"] = ED.erreur.length() || !n ? ED.erreur : M.erreur; d["essais"] = n; d["dans"] = ED.voulu ? max(0, (int)(int32_t)(ED.quand - millis()) / 1000) : -1;
  d["coupure"] = n && !ED.erreur.length() && !M.erreur.length() && (r == ESP_RST_POWERON || r == ESP_RST_BROWNOUT);
  d["essai"]["vu"] = essaiVu; d["essai"]["max"] = ESSAI_S; d["essai"]["cours"] = essaiEnCours; d["essai"]["prog"] = VERSION_ESSAI == 1; d["essai"]["reste"] = essaiReste; d["retiree"] = licRet[1] ? licRet[1] : licRet[0]; d["suivi"] = suiviOk;
}
