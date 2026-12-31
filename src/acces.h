// Accès WiFi propre à chaque appareil : nom GlowEyes-7F3A (fin de l'adresse MAC) et mot de passe tiré au hasard
// au premier démarrage, gardé en mémoire. Il ne dérive jamais de la MAC, qui est visible par tout le monde.
//   Écrans  : QR code sur l'œil gauche, nom et mot de passe en clair sur l'œil droit, jusqu'à la première connexion
//             d'un téléphone (3 min au plus par démarrage, puis les yeux s'animent). Si l'appli ne s'ouvre pas toute
//             seule sur le téléphone, un second QR code l'ouvre. Pour revoir le premier ensuite :
//             éteindre et rallumer 3 fois de suite, en moins de 5 s à chaque fois.
//             À tout moment, un téléphone qui rejoint le WiFi de l'appareil fait apparaître ce second QR code (20 s).
//             WiFi de la maison réglé : QR code de l'appli sur ce réseau, 8 s à chaque démarrage.
//   Console : mêmes accès au démarrage, rappelés toutes les 15 s tant qu'aucun téléphone ne s'est connecté,
//             puis à chaque appui sur Entrée. Utile pour tester la carte avant de câbler les écrans.
// Un appareil déjà utilisé avec une version d'avant la 1.10 garde son nom de WiFi et son mot de passe.
#pragma once
#include <bootloader_random.h>
#include <nvs_flash.h>
#include <lgfx/utility/lgfx_qrcode.h>    // fournie avec LovyanGFX (licence MIT)

#define QR_PREMIER_MS  180000UL
#define QR_RAPPEL_MS   120000UL
#define QR_PAGE_MS     60000UL           // second QR code (ouvrir l'appli)
#define QR_MAISON_MS   8000UL            // à chaque démarrage, WiFi de la maison réglé : QR code de l'appli (0 = jamais)
#define QR_ALTERNE_MS  15000UL           // rappel : les deux QR codes à tour de rôle
#define QR_VISITE_MS   20000UL           // un téléphone rejoint le WiFi plus tard : QR code de l'appli, puis retour des yeux
#define ATTENTE_PAGE_MS 1500UL           // temps laissé au téléphone pour ouvrir l'appli tout seul

static struct {
  String mdp;
  bool suffixe = true;                   // nom suivi de la fin de la MAC (faux : appareil d'avant la 1.10)
  bool vu = false;                       // un téléphone s'est déjà connecté
  bool rappel = false;                   // 3 allumages rapides : accès réaffichés
  bool affiche = false, compte = false;
  bool etapePage = false, pageVue = false;   // second QR code affiché, déjà montré
  bool codeDemande = false, codeVu = false;  // code à 6 chiffres demandé par l'appli, affiché
  bool attendMaison = false, maison = false;   // QR code de l'appli sur le WiFi de la maison : attendu, affiché
  uint32_t tAffiche = 0, tConsole = 0, tTelephone = 0, tDebut = 0;
  int secondes = -1;                     // décompte affiché
  uint16_t fond = 0;                     // couleur de l'étape affichée
  bool okVu = false;                     // « Connecté ! » affiché entre les deux QR codes
  uint32_t recuTraite = 0, tVisite = 0, dureePage = QR_PAGE_MS;
} X;
static volatile uint32_t telephoneRecu = 0;              // instant où un téléphone a reçu son adresse IP : le mot de passe était bon
bool appliOuverte = false;                               // la page tourne sur un téléphone relié à l'appareil (web.h)

bool paActif();                                          // web.h

const char* accesMdp() { return X.mdp.c_str(); }

String nomWifi() {
  if (!X.suffixe) return PR.nom;
  String s = MAC6.substring(2); s.toUpperCase();
  return PR.nom + "-" + s;
}

String gardeCodeYeux(); bool gardeCodeAttendu(); uint32_t gardeCodeReste(); void gardeCodeOublier();         // garde.h : code à 6 chiffres
String gardeCodeQR();                                    // garde.h : code provisoire du QR code de la maison

static String mdpHasard(bool radio = false) {                              // 10 signes sur 31, sans ceux qui se confondent (0 o, 1 i l) : ≈ 49 bits
  static const char SIGNES[] = "abcdefghjkmnpqrstuvwxyz23456789";
  String s;
  if (!radio) bootloader_random_enable();                // vrai hasard même radio éteinte ; à couper avant de lancer le WiFi
  while (s.length() < 10) { const uint8_t r = esp_random() >> 24; if (r < 248) s += SIGNES[r % 31]; }   // 248 = 8 x 31 : tirage égal
  if (!radio) bootloader_random_disable();
  return s;
}

bool appareilConnu() {                                   // déjà réglé par une version d'avant la 1.10
  for (const char* c : {"teinte", "langue", "nom", "w_ssid", "p_on", "carac", "alim_ext"}) if (prefs.isKey(c)) return true;
  return false;
}

void accesCharger() {                                    // avant le WiFi, réglages ouverts
  X.mdp = prefs.getString("pa_mdp", "");
  if (X.mdp.length() >= 8) { X.suffixe = prefs.getBool("pa_suf", true); X.vu = prefs.getBool("pa_vu", false); }
  else {
    const bool ancien = appareilConnu();                 // réglages d'une version précédente : on ne change rien pour son propriétaire
    X.mdp = ancien ? String(PA_MDP_ANCIEN) : strlen(PA_MDP) >= 8 ? String(PA_MDP) : mdpHasard();
    X.suffixe = !ancien;
    X.vu = ancien && !(prefs.isKey("anim") && !prefs.isKey("carac"));   // 1.4.1 et avant : WiFi GlowDeer / glowdeer, qui change ici : on l'affiche
    prefs.putBool("pa_suf", X.suffixe); prefs.putBool("pa_vu", X.vu); prefs.putString("pa_mdp", X.mdp);
  }
  if (esp_reset_reason() == ESP_RST_POWERON) {           // vraie mise sous tension : ni réveil, ni redémarrage après réglage
    const uint8_t n = prefs.getUChar("pa_on", 0) + 1;
    X.rappel = n >= 3; X.compte = true;
    prefs.putUChar("pa_on", min<uint8_t>(n, 3));                       // un de plus que nécessaire ne fait plus tout recommencer
  }
  // Adresse donnée à un téléphone qui vient d'arriver ; les renouvellements d'adresse d'un téléphone déjà là ne comptent pas.
  static volatile bool nouveau = false;
  WiFi.onEvent([](arduino_event_id_t, arduino_event_info_t) { nouveau = true; }, ARDUINO_EVENT_WIFI_AP_STACONNECTED);
  WiFi.onEvent([](arduino_event_id_t, arduino_event_info_t) { if (nouveau) { nouveau = false; telephoneRecu = millis() | 1; } }, ARDUINO_EVENT_WIFI_AP_STAIPASSIGNED);
}

// Remise à zéro complète, comme un appareil neuf : réglages, accès WiFi et réseau de la maison gardé par la puce elle-même.
// Au redémarrage, nouveau mot de passe et QR code. À faire avant de donner ou de vendre un appareil déjà testé.
void remiseAZero() {
  Serial.println("remise à zéro"); Serial.flush();
  if (mqtt.connected()) { mqtt.publish((BASE + "/dispo").c_str(), "offline", true); mqtt.disconnect(); }
  String cles[2]; for (int i = 0; i < 2; i++) cles[i] = prefs.getString(LIC_CLE[i], "");      // les clés appartiennent à la carte : elles restent
  const uint16_t essai = prefs.getUShort("pack_essai", 0);              // l'essai gratuit aussi : il ne sert qu'une fois
  const uint8_t orig = prefs.getUChar("m_orig", 0); const String origV = prefs.getString("m_orig_v", "");      // et l'origine vérifiée du programme
  prefs.end();
  WiFi.mode(WIFI_OFF);
  nvs_flash_erase();
  if ((cles[0].length() || cles[1].length() || essai || origV.length()) && nvs_flash_init() == ESP_OK && prefs.begin("renne", false)) {
    for (int i = 0; i < 2; i++) if (cles[i].length()) prefs.putString(LIC_CLE[i], cles[i]);
    if (essai) prefs.putUShort("pack_essai", essai);
    if (origV.length()) { prefs.putUChar("m_orig", orig); prefs.putString("m_orig_v", origV); }
    prefs.end();
  }
  ESP.restart();
}

void accesConsole() {
  X.tConsole = millis();
  if (!paActif()) { Serial.println("WiFi GlowEyes coupé : éteindre puis rallumer / GlowEyes WiFi is off: power cycle"); return; }
  Serial.printf("\n---- WiFi ----------------------------------------\n"
                "  Nom / Name              : %s\n  Mot de passe / Password : %s\n  Appli / App             : http://%s\n"
                "  Entrée = réafficher / Press Enter to show again\n--------------------------------------------------\n\n",
                nomWifi().c_str(), X.mdp.c_str(), WiFi.softAPIP().toString().c_str());
}

// ------------------------------------------------------------------ écrans
static String qrTexte() {                                // format reconnu par l'appareil photo des téléphones
  String n;
  for (char c : nomWifi()) { if (strchr("\\;,:\"", c)) n += '\\'; n += c; }
  return "WIFI:T:WPA;S:" + n + ";P:" + X.mdp + ";;";
}

static bool qrCalculer(const String& t, QRCode& q, uint8_t* modules) {    // le plus lisible d'abord : gros modules, puis correction moyenne
  static const uint8_t ESSAIS[][2] = {{2, ECC_MEDIUM}, {3, ECC_MEDIUM}, {3, ECC_LOW}, {4, ECC_LOW}, {5, ECC_LOW}, {6, ECC_LOW}};
  for (auto& e : ESSAIS) if (lgfx_qrcode_initText(&q, modules, e[0], e[1], t.c_str()) == 0) return true;
  return false;
}

static void texteCentre(const String& s, int y, const lgfx::IFont* f, uint16_t c) {   // réduit si besoin pour tenir dans le rond
  img.setFont(f); img.setTextSize(1); img.setTextColor(c); img.setTextDatum(textdatum_t::middle_center);
  const int l = img.textWidth(s);
  if (l > 204) img.setTextSize(204.f / l);
  img.drawString(s, 120, y);
  img.setTextSize(1);
}

// Une couleur par étape, pour ne pas confondre les deux QR codes : bleu = rejoindre le WiFi, vert = connecté, orange = ouvrir l'appli.
// Le QR code lui-même reste noir sur blanc : c'est ce que les téléphones lisent le mieux.
#define FOND_WIFI  lgfx::color565(18, 82, 196)
#define FOND_OK    lgfx::color565(20, 132, 66)
#define FOND_APPLI lgfx::color565(212, 76, 20)
#define ANNEAU_IN  111                                   // anneau du décompte (rayons), hors de la marge blanche du QR code
#define ANNEAU_OUT 118
struct Ligne { String texte; int y; bool grande; uint16_t couleur; };
enum Icone : uint8_t { ICONE_WIFI, ICONE_TELEPHONE };

static void icone(Icone i, int y, uint16_t fond) {       // dans img, centrée en x = 120
  if (i == ICONE_WIFI) {
    for (int k = 0; k < 3; k++) img.fillArc(120, y + 14, 11 + 10 * k, 16 + 10 * k, 225, 315, TFT_WHITE);
    img.fillCircle(120, y + 12, 4, TFT_WHITE);
  } else {
    img.fillRoundRect(107, y - 21, 26, 42, 5, TFT_WHITE); img.fillRect(110, y - 15, 20, 27, fond); img.fillCircle(120, y + 16, 2, fond);
  }
}

static uint32_t accesTotal() {                           // durée complète de l'étape affichée
  return X.codeVu ? 90000UL : X.maison ? QR_MAISON_MS : X.rappel ? QR_RAPPEL_MS : X.tTelephone ? X.dureePage : QR_PREMIER_MS;
}
static long accesReste() {                               // ms avant le retour des yeux
  const uint32_t m = millis();
  if (X.codeVu) return (long)gardeCodeReste();
  if (X.maison) return (long)QR_MAISON_MS - (long)(m - X.tAffiche);
  if (X.rappel) return (long)QR_RAPPEL_MS - (long)(m - X.tDebut);
  if (X.tTelephone) return (long)X.dureePage - (long)(m - X.tTelephone);
  return (long)QR_PREMIER_MS - (long)(m - X.tDebut);
}

// Décompte sur les deux yeux (on n'en voit souvent qu'un à la fois) : anneau qui se vide dans le sens des aiguilles, secondes en clair.
// Même dessin dans img (oy : haut de la bande) et directement sur l'écran, chaque seconde.
static void decompte(lgfx::LGFXBase* e, int oeil, int s, int oy, bool entier) {
  const bool blanc = oeil == 0 && !X.codeVu;             // œil gauche : fond blanc du QR code
  const uint16_t fond = blanc ? TFT_WHITE : X.codeVu ? TFT_BLACK : X.fond, plein = blanc || X.codeVu ? X.fond : TFT_WHITE;
  const uint16_t vide = blanc ? lgfx::color565(222, 222, 226) : X.codeVu ? lgfx::color565(40, 40, 46) : lgfx::color565(0, 0, 0);
  const float fait = 360.f * (1 - min(1.f, s * 1000.f / accesTotal()));
  auto arc = [&](float a, float b, uint16_t c) {         // angles depuis midi
    if (b <= a) return;
    a += 270; b += 270;
    if (a >= 360) { a -= 360; b -= 360; }
    if (b <= 360) e->fillArc(120, 120 - oy, ANNEAU_OUT, ANNEAU_IN, a, b, c);
    else { e->fillArc(120, 120 - oy, ANNEAU_OUT, ANNEAU_IN, a, 360, c); e->fillArc(120, 120 - oy, ANNEAU_OUT, ANNEAU_IN, 0, b - 360, c); }
  };
  if (entier) arc(fait, 360, plein);
  arc(entier ? 0 : max(0.f, fait - 360000.f / accesTotal() - 1), fait, vide);
  if (X.codeVu) return;                                  // les 6 chiffres prennent toute la place
  char b[12]; if (s >= 60) snprintf(b, sizeof b, "%d:%02d", s / 60, s % 60); else snprintf(b, sizeof b, "%d s", s);
  e->setFont(&fonts::Font2); e->setTextSize(1); e->setTextDatum(textdatum_t::middle_center);
  if (blanc) { e->setTextColor(TFT_BLACK, fond); e->setTextPadding(44); e->drawString(b, 120, 208 - oy); }
  else {
    const String txt = String(langue == 1 ? "Les yeux dans " : langue == 2 ? "Eyes in " : "Yeux / Eyes : ") + b;
    e->setTextColor(TFT_WHITE, fond); e->setTextPadding(132); e->drawString(txt, 120, 196 - oy);
  }
  e->setTextPadding(0);
}
static int accesSecondes() { return max(0L, (accesReste() + 999) / 1000); }
static void accesDecompte() {
  const int s = accesSecondes();
  if (s == X.secondes) return;
  X.secondes = s;
  for (int k = 0; k < 2; k++) { LGFX_Device* e = progEcran(k); e->startWrite(); decompte(e, k, s, 0, false); e->endWrite(); }
}

static void poser(int oeil, int oy) {                    // envoie la bande dessinée dans img
  img.pushSprite(progEcran(oeil), 0, oy);
}

static void accesEcrans(const String& contenu, uint16_t fond, Icone ic, std::initializer_list<Ligne> lignes) {   // QR code sur l'œil gauche, étape sur le droit
  if (!img.getBuffer()) return;
  communFin();
  ecranG.wakeup(); ecranD.wakeup();
  X.fond = fond; X.okVu = false; X.affiche = true; X.tAffiche = millis(); X.secondes = accesSecondes();
  QRCode q; uint8_t modules[256];                        // version 6 : 41 x 41 modules = 211 octets
  const bool ok = qrCalculer(contenu, q, modules);
  const int px = ok ? 150 / q.size : 0, o = ok ? (240 - q.size * px) / 2 : 0;   // tient dans l'anneau, avec sa marge blanche
  for (int oy = 0; oy < 240; oy += BANDE) {
    img.fillScreen(TFT_WHITE);
    if (ok) for (int y = 0; y < q.size; y++) for (int x = 0; x < q.size; x++)
      if (lgfx_qrcode_getModule(&q, x, y)) img.fillRect(o + x * px, o + y * px - oy, px, px, TFT_BLACK);
    decompte(&img, 0, X.secondes, oy, true);
    poser(0, oy);
  }
  for (int oy = 0; oy < 240; oy += BANDE) {
    img.fillScreen(fond);
    icone(ic, 44 - oy, fond);
    for (const Ligne& l : lignes) texteCentre(l.texte, l.y - oy, l.grande ? (const lgfx::IFont*)&fonts::Font4 : (const lgfx::IFont*)&fonts::Font2, l.couleur);
    decompte(&img, 1, X.secondes, oy, true);
    poser(1, oy);
  }
  luminosite(max<int>(E.lum, 120));
}

static void accesMontrerOk() {                           // le téléphone vient de rejoindre le WiFi : grande coche sur les deux yeux
  if (!img.getBuffer()) return;
  X.okVu = true;
  for (int k = 0; k < 2; k++) for (int oy = 0; oy < 240; oy += BANDE) {
    img.fillScreen(FOND_OK);
    img.drawWideLine(78, 96 - oy, 108, 126 - oy, 8, TFT_WHITE); img.drawWideLine(108, 126 - oy, 164, 66 - oy, 8, TFT_WHITE);
    texteCentre(langue == 1 ? "C'est bon !" : langue == 2 ? "Connected!" : "OK", 172 - oy, &fonts::Font4, TFT_WHITE);
    poser(k, oy);
  }
}

static void accesMontrerWifi() {                         // étape 1 : rejoindre le WiFi
  X.etapePage = false;
  accesEcrans(qrTexte(), FOND_WIFI, ICONE_WIFI, {{langue == 1 ? "1. Le WiFi" : "1. WiFi", 84, true, TFT_WHITE}, {nomWifi(), 114, true, TFT_WHITE},
    {langue == 1 ? "Mot de passe" : langue == 2 ? "Password" : "Mot de passe / Password", 140, false, TFT_WHITE},
    {X.mdp, 164, true, TFT_YELLOW}});
}

static void accesMontrer() {
  X.tTelephone = 0; X.pageVue = false; X.dureePage = QR_PAGE_MS; X.tDebut = millis(); appliOuverte = false;
  accesMontrerWifi();
}

static void accesMontrerPage() {                         // étape 2 : ouvrir l'appli, si le téléphone ne l'a pas fait tout seul
  X.etapePage = X.pageVue = true;
  const String ip = WiFi.softAPIP().toString();
  const String no = X.dureePage == QR_PAGE_MS ? "2. " : "";                  // seconde étape, ou simple visite d'un téléphone déjà connu
  accesEcrans("http://" + ip, FOND_APPLI, ICONE_TELEPHONE, {{no + (langue == 1 ? "L'appli" : langue == 2 ? "The app" : "Appli / App"), 90, true, TFT_WHITE},
    {langue == 1 ? "Vise ce QR code pour l'ouvrir" : langue == 2 ? "Scan this QR code to open it" : "Ouvrir l'appli / Open the app", 122, false, TFT_WHITE},
    {ip, 154, true, TFT_WHITE}});
}

static void accesMontrerMaison() {                       // le nom .local dans le QR code (il ne change jamais) et un code provisoire qui ouvre l'appli, l'IP en clair en secours
  X.maison = true; appliOuverte = false;
  const String ip = WiFi.localIP().toString(), nom = nomReseau() + ".local";
  accesEcrans("http://" + nom + "/#k=" + gardeCodeQR(), FOND_APPLI, ICONE_TELEPHONE, {{langue == 1 ? "L'appli" : langue == 2 ? "The app" : "Appli / App", 90, true, TFT_WHITE},
    {nom, 126, true, TFT_WHITE}, {ip, 156, false, TFT_WHITE}});
}

void accesDemanderCode() { X.codeDemande = true; }       // garde.h : affiché au prochain tour de boucle

static void accesMontrerCode() {                         // 3 chiffres au-dessus, 3 en dessous, sur les deux yeux : lisible même bordé par les paupières
  if (!img.getBuffer()) return;
  communFin();
  ecranG.wakeup(); ecranD.wakeup();
  const String c = gardeCodeYeux(), l[2] = {c.substring(0, 3), c.substring(3)};
  X.codeVu = true; X.fond = FOND_APPLI; X.secondes = accesSecondes();
  for (int oy = 0; oy < 240; oy += BANDE) {
    img.fillScreen(TFT_BLACK);
    img.setFont(&fonts::Font4); img.setTextSize(3); img.setTextColor(TFT_WHITE); img.setTextDatum(textdatum_t::middle_center);
    for (int k = 0; k < 2; k++) img.drawString(l[k], 120, 84 + 78 * k - oy);
    img.setTextSize(1);
    decompte(&img, 0, X.secondes, oy, true);
    poser(0, oy); poser(1, oy);
  }
  luminosite(max<int>(E.lum, 120));
  X.affiche = X.maison = true; X.okVu = false; X.attendMaison = false; X.tAffiche = millis();
}

void accesFin() {                                        // retour aux yeux (ou au noir s'ils sont éteints)
  if (!X.affiche) return;
  if (!X.maison) { X.recuTraite = telephoneRecu; X.rappel = false; }     // ce téléphone a eu son QR code
  X.affiche = X.maison = X.codeVu = false; X.tVisite = 0;
  if (yeuxVisibles()) ouvrirYeux();
  else { luminosite(0); ecranG.sleep(); ecranD.sleep(); }
}

void accesDemarrer() {                                   // fin de setup() : point d'accès allumé, écran de test passé
  accesConsole();
  if (paActif() && (X.rappel || !X.vu)) accesMontrer();
  else X.attendMaison = QR_MAISON_MS > 0 && !accesMasques() && reseauConfigure() && esp_reset_reason() != ESP_RST_DEEPSLEEP;
}

int sommes = 0; uint32_t tSomme = 0, dSomme = 0;                          // échanges passés paupières fermées, et durée du dernier
void yeuxSomnoler(bool oui) {
  if (oui) tSomme = millis(); else dSomme = millis() - tSomme;
  if (!yeuxVisibles() || X.affiche || mireVisible() || !img.getBuffer()) return;
  if (oui) { for (int k = 1; k <= 6; k++) { E.paupiere = max(E.paupiere, k / 6.f); dessiner(millis()); } sommes++; }
  else { E.paupiere = 1; E.clign = 0; E.tClign = millis() - 110; }       // elles se rouvrent comme à la fin d'un clignement
}
bool accesBoucle(uint32_t t) {                           // vrai tant que les accès sont affichés à la place des yeux
  if (X.compte && t > 15000) { X.compte = false; prefs.putUChar("pa_on", 0); }     // resté allumé : ce n'était pas un allumage rapide
  if (telephoneRecu && !X.vu) { X.vu = true; prefs.putBool("pa_vu", true); }
  bool entree = false;
  while (Serial.available()) { const int c = Serial.read(); if (c == '\n' || c == '\r') entree = true; }
  if (entree || (!X.vu && paActif() && t - X.tConsole > 15000)) accesConsole();
  if (X.codeDemande) { X.codeDemande = false; if (!X.codeVu) accesMontrerCode(); }
  if (X.codeVu) {
    if (gardeCodeAttendu()) { accesDecompte(); return true; }
    accesFin(); return false;                            // tapé, épuisé ou périmé : retour des yeux
  }
  if (X.attendMaison) {
    if (!yeuxVisibles() || t > 25000) X.attendMaison = false;                     // yeux éteints, ou WiFi trop long à venir : tant pis
    else if (reseauConnecte()) { X.attendMaison = false; accesMontrerMaison(); }
  }
  if (!X.affiche) {                                      // à tout moment : un téléphone arrive, QR code de l'appli s'il ne l'ouvre pas seul
    if (telephoneRecu != X.recuTraite) { X.recuTraite = telephoneRecu; X.tVisite = millis() | 1; appliOuverte = false; }
    if (!X.tVisite || millis() - X.tVisite < ATTENTE_PAGE_MS) return false;
    X.tVisite = 0;
    if (accesMasques() || appliOuverte || paClients() == 0 || !yeuxVisibles()) return false;
    X.tTelephone = millis() | 1; X.dureePage = QR_VISITE_MS;
    accesMontrerPage();
    return X.affiche;
  }
  const uint32_t d = millis() - X.tAffiche;
  if (X.maison) {
    if (appliOuverte || accesReste() <= 0) { accesFin(); return false; }
    accesDecompte();
    return true;
  }
  if (!paActif()) { accesFin(); return false; }
  // Un téléphone est là (même reconnecté tout seul pendant le logo) : on lui laisse le temps d'ouvrir l'appli, puis QR code de l'appli.
  if (!X.tTelephone && telephoneRecu && paClients() > 0) { X.tTelephone = millis() | 1; appliOuverte = false; accesMontrerOk(); }
  if (X.tTelephone && appliOuverte) { accesFin(); return false; }
  if (accesReste() <= 0) { accesFin(); return false; }
  if (X.tTelephone) {
    if (!X.etapePage && millis() - X.tTelephone > ATTENTE_PAGE_MS && (!X.pageVue || d > QR_ALTERNE_MS)) accesMontrerPage();
    else if (X.etapePage && X.rappel && d > QR_ALTERNE_MS) accesMontrerWifi();   // rappel : le QR code du WiFi revient, pour un autre téléphone
  }
  if (!X.okVu) accesDecompte();
  return true;
}
