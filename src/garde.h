// Garde de l'appli : qui a le droit de piloter l'appareil. Inclus par web.h.
//   WiFi de l'appareil : le mot de passe WPA2, propre à chaque appareil, a déjà été donné. Rien de plus à faire.
//   WiFi de la maison  : tout est fermé tant que le téléphone ne s'est pas fait reconnaître, une fois pour toutes :
//     - tout seul, pour le téléphone de la mise en service : il vient de régler le WiFi de la maison depuis celui de
//       l'appareil, donc avec son mot de passe. Première appli ouverte dans les 10 min, une seule fois ;
//     - avec le bouton « Afficher le code » de l'appli : 6 chiffres sur les yeux, à taper sur le téléphone. Rien à
//       débrancher, et il faut être devant l'appareil. Un code sert une fois, 90 s, 5 essais ;
//     - en visant le QR code affiché sur l'œil à l'allumage (code provisoire, change à chaque allumage) ;
//     - ou en tapant le mot de passe de l'appareil. Il ne circule jamais : l'appareil envoie un défi, le téléphone
//       répond HMAC-SHA256(mot de passe, défi). Il reçoit alors un jeton de 128 bits, gardé dans un cookie.
//   L'appli a deux adresses, http://nom.local et l'adresse IP, et un navigateur ne montre à l'une rien de ce que l'autre lui a donné.
//   Une fois reconnue, la page passe donc une fois par l'autre adresse avec un laissez-passer (20 s, un seul usage), puis revient.
//   Seules la page, ses images et /acces répondent sans jeton. Une adresse ajoutée plus tard est donc fermée d'office.
//   Remise à zéro (/usine) : nouveau jeton, tous les téléphones sont oubliés.
#pragma once
#include <mbedtls/md.h>

#define DEFI_MS        120000UL          // durée de vie d'un défi
#define CODE_QR_MS     180000UL          // durée de vie du code du QR code, à partir de son affichage
#define CODE_YEUX_MS   90000UL           // durée d'affichage et de validité du code à 6 chiffres
#define ACCUEIL_MS     600000UL          // après la mise en service, délai pour ouvrir l'appli sur le WiFi de la maison
#define ACCUEIL_ESSAIS 3                 // allumages pendant lesquels ce délai est accordé, si l'appli n'a pas été ouverte
#define RELAIS_MS      20000UL           // durée de vie du laissez-passer vers l'autre adresse
#define CODE_PAUSE_MS  15000UL           // entre deux demandes de code
#define ECHECS_LIBRES  5                 // ensuite : un essai toutes les 10 s
#define ATTENTE_ESSAI  10000UL
#define COOKIE         "gloweyes"

static struct {
  String jeton, codeQR, codeYeux;
  uint8_t secret[32];                    // signe les défis, change à chaque démarrage
  uint32_t tCode = 0, tCodeYeux = 0, tDemande = 0, dernierDefi = 0, tEchec = 0;
  int echecs = 0, essaisCode = 0;
  String relais, retour; uint32_t tRelais = 0;   // laissez-passer vers l'autre adresse, et adresse où revenir
  bool accueil = false;                  // le téléphone de la mise en service est attendu
  bool envoiPermis = false;              // envoi de firmware en cours : vérifié avant le premier octet
} G;

static String hexa(const uint8_t* o, int n) { String s; char b[3]; while (n--) { snprintf(b, 3, "%02x", *o++); s += b; } return s; }

static String hmac(const uint8_t* cle, size_t nc, const String& m) {
  uint8_t r[32] = {};
  mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), cle, nc, (const uint8_t*)m.c_str(), m.length(), r);
  return hexa(r, 32);
}
static String hmac(const String& cle, const String& m) { return hmac((const uint8_t*)cle.c_str(), cle.length(), m); }

static bool pareil(const String& a, const String& b) {   // durée constante : ne dit pas où ça diffère
  if (!a.length() || a.length() != b.length()) return false;
  uint8_t d = 0; for (size_t i = 0; i < a.length(); i++) d |= a[i] ^ b[i];
  return d == 0;
}

void gardeMiseEnService();
void gardeCharger() {                                    // avant le WiFi : vrai hasard, comme pour le mot de passe
  uint8_t o[16];
  bootloader_random_enable(); esp_fill_random(o, sizeof o); esp_fill_random(G.secret, sizeof G.secret); bootloader_random_disable();
  // Mise à jour depuis une version sans garde (1.10 et avant) : l'appli était ouverte à tous sur le WiFi de la maison. Le premier
  // téléphone qui l'ouvre ensuite (celui qui a lancé la mise à jour, en général) est reconnu tout seul, comme après une mise en service.
  if (!prefs.isKey("pa_jet") && prefs.getString("w_ssid", "").length()) gardeMiseEnService();
  G.jeton = prefs.getString("pa_jet", "");
  if (G.jeton.length() != 32) { G.jeton = hexa(o, 16); prefs.putString("pa_jet", G.jeton); }
  if (const uint8_t n = prefs.getUChar("pa_mise", 0)) { G.accueil = true; if (n > 1) prefs.putUChar("pa_mise", n - 1); else prefs.remove("pa_mise"); }
}

void gardeMiseEnService() { prefs.putUChar("pa_mise", ACCUEIL_ESSAIS); }     // WiFi de la maison réglé depuis celui de l'appareil
static bool gardeAccueil() {                             // vrai une seule fois
  const bool ok = G.accueil && millis() < ACCUEIL_MS;
  if (G.accueil) { G.accueil = false; prefs.remove("pa_mise"); }
  return ok;
}

String gardeCodeQR() {                                   // nouveau code à chaque affichage du QR code de la maison
  G.codeQR = mdpHasard(true); G.tCode = millis();
  return G.codeQR;
}
static bool codeValable() { return G.codeQR.length() && millis() - G.tCode < CODE_QR_MS; }

String gardeCodeYeux() {                                 // code à 6 chiffres, affiché par acces.h
  char b[7]; snprintf(b, sizeof b, "%06lu", (unsigned long)(esp_random() % 1000000UL));
  G.codeYeux = b; G.tCodeYeux = millis(); G.essaisCode = 0;
  return G.codeYeux;
}
bool gardeCodeAttendu() { return G.codeYeux.length() && millis() - G.tCodeYeux < CODE_YEUX_MS; }   // faux : servi, épuisé ou périmé
uint32_t gardeCodeReste() { const uint32_t m = millis() - G.tCodeYeux; return m < CODE_YEUX_MS ? CODE_YEUX_MS - m : 0; }   // décompte sur les yeux
void gardeCodeOublier() { G.codeYeux = ""; }

static String nouveauDefi() {
  uint32_t t = millis(); if (t == G.dernierDefi) t++;
  char b[9]; snprintf(b, sizeof b, "%08lx", (unsigned long)t);
  return String(b) + hmac(G.secret, sizeof G.secret, b).substring(0, 32);
}

// 200 reconnu, 401 refusé, 409 défi périmé (la page en redemande un), 429 trop d'essais
static int gardeEssai(const String& defi, const String& rep) {
  if (G.echecs >= ECHECS_LIBRES && millis() - G.tEchec < ATTENTE_ESSAI) return 429;
  if (defi.length() != 40) return 409;
  const String b = defi.substring(0, 8); const uint32_t t = strtoul(b.c_str(), nullptr, 16);
  if (millis() - t >= DEFI_MS || (G.dernierDefi && (int32_t)(t - G.dernierDefi) <= 0) ||                  // périmé, ou déjà servi
      !pareil(defi.substring(8), hmac(G.secret, sizeof G.secret, b).substring(0, 32))) return 409;        // ou pas de cet appareil
  if (pareil(rep, hmac(X.mdp, defi)) || (codeValable() && pareil(rep, hmac(G.codeQR, defi)))) { G.dernierDefi = t; G.echecs = 0; return 200; }
  if (gardeCodeAttendu() && pareil(rep, hmac(G.codeYeux, defi))) { gardeCodeOublier(); G.dernierDefi = t; G.echecs = 0; return 200; }
  if (gardeCodeAttendu() && ++G.essaisCode >= ECHECS_LIBRES) gardeCodeOublier();
  G.echecs++; G.tEchec = millis();
  return 401;
}

static bool cookieBon(const String& c) {                 // « a=1; gloweyes=<jeton>; b=2 »
  for (int i = 0; i < (int)c.length();) {
    int f = c.indexOf(';', i); if (f < 0) f = c.length();
    String s = c.substring(i, f); s.trim();
    if (s.startsWith(COOKIE "=") && pareil(s.substring(sizeof COOKIE), G.jeton)) return true;
    i = f + 1;
  }
  return false;
}

static bool memeOrigine(const String& origine, const String& hote) {   // un autre site ouvert dans le navigateur ne commande rien
  return !origine.length() || origine.equalsIgnoreCase("http://" + hote);
}

static bool parWifiAppareil(WebServer& s) {
  if (!paOn || s.client().localIP() != WiFi.softAPIP()) return false;
  const String h = s.hostHeader();
  return h == WiFi.softAPIP().toString() || h.equalsIgnoreCase(nomReseau() + ".local");
}

static bool autorise(WebServer& s) {
  return memeOrigine(s.header("Origin"), s.hostHeader()) && (parWifiAppareil(s) || cookieBon(s.header("Cookie")));
}

bool reglagesVerrouilles();                              // PRO : réglages fermés par le revendeur
static bool envoiAutorise(WebServer& s) {
  return autorise(s) && !reglagesVerrouilles();
}

static bool permisVerrouille(const String& u) {           // réglages verrouillés : ce qui ne change rien reste possible
  for (const char* p : {"/pro", "/acces", "/acces/code", "/acces/accueil", "/relais", "/heure", "/langue", "/cligner", "/clin", "/maj/verifier"}) if (u == p) return true;
  return false;
}
static bool ouvertATous(const String& u) {
  for (const char* p : {"/", "/acces", "/acces/code", "/acces/accueil", "/acces/relais", "/icone.png", "/icone.svg", "/logo.svg", "/lapin.webp", "/renne.webp"}) if (u == p) return true;
  return false;
}


static void envoyerJeton(WebServer& s) { s.sendHeader("Set-Cookie", COOKIE "=" + G.jeton + "; Path=/; Max-Age=31536000; HttpOnly; SameSite=Strict"); }

static void gardeInstaller(WebServer& s) {
  static const char* ENTETES[] = {"Cookie", "Origin"};
  s.collectHeaders(ENTETES, 2);
  s.addMiddleware([](WebServer& s, Middleware::Callback suite) {
    s.sendHeader("X-Frame-Options", "DENY");
    if (paOn && s.client().localIP() == WiFi.softAPIP() && !parWifiAppareil(s)) { portail(); return true; }   // sondes du portail captif, sites détournés : renvoi vers la page
    if (ouvertATous(s.uri()) || autorise(s)) {
      if (s.method() == HTTP_POST && !permisVerrouille(s.uri()) && reglagesVerrouilles()) { s.sendHeader("Cache-Control", "no-store"); s.send(423, "text/plain", "VERROU"); return true; }
      return suite();
    }
    s.sendHeader("Cache-Control", "no-store"); s.send(401, "text/plain", "acces");
    return true;
  });
  s.on("/acces", HTTP_GET, [] {
    JsonDocument d; d["nom"] = nomAppareil(); d["wifi"] = nomWifi(); d["defi"] = nouveauDefi();
    String out; serializeJson(d, out); srv.sendHeader("Cache-Control", "no-store"); srv.send(200, "application/json", out);
  });
  s.on("/acces/accueil", HTTP_POST, [] {                  // demandé par la page avant d'afficher le cadenas
    srv.sendHeader("Cache-Control", "no-store");
    if (memeOrigine(srv.header("Origin"), srv.hostHeader()) && gardeAccueil()) { envoyerJeton(srv); srv.send(200, "text/plain", "OK"); }
    else srv.send(401, "text/plain", "acces");
  });
  s.on("/acces/code", HTTP_POST, [] {                     // affiche le code sur les yeux ; déjà affiché : on le garde
    if (!memeOrigine(srv.header("Origin"), srv.hostHeader())) { srv.send(401, "text/plain", "acces"); return; }
    if (!gardeCodeAttendu()) {
      if (majEnCours || (G.tDemande && millis() - G.tDemande < CODE_PAUSE_MS)) { srv.send(429, "text/plain", "attendre"); return; }
      G.tDemande = millis() | 1; accesDemanderCode();
    }
    srv.send(204);
  });
  s.on("/relais", HTTP_POST, [] {                         // appli reconnue : laissez-passer pour l'autre adresse
    if (!reseauConnecte() || parWifiAppareil(srv)) { srv.send(204); return; }
    G.relais = mdpHasard(true); G.tRelais = millis(); G.retour = srv.hostHeader();
    srv.sendHeader("Cache-Control", "no-store"); srv.send(200, "text/plain", G.relais);
  });
  s.on("/acces/relais", HTTP_GET, [] {
    srv.sendHeader("Cache-Control", "no-store");
    if (!srv.hasArg("c")) {                               // « es-tu joignable, et bien le même appareil ? » : lisible seulement depuis nos deux adresses
      const String o = srv.header("Origin");
      if (o.equalsIgnoreCase("http://" + nomReseau() + ".local") || o == "http://" + WiFi.localIP().toString()) srv.sendHeader("Access-Control-Allow-Origin", o);
      srv.send(200, "text/plain", "OK"); return;
    }
    if (millis() - G.tRelais < RELAIS_MS && pareil(srv.arg("c"), G.relais)) envoyerJeton(srv);
    G.relais = "";
    srv.sendHeader("Location", G.retour.length() ? "http://" + G.retour + "/" : String("/")); srv.send(302);
  });
  s.on("/acces", HTTP_POST, [] {
    JsonDocument d;
    if (!memeOrigine(srv.header("Origin"), srv.hostHeader()) || deserializeJson(d, srv.arg("plain"))) { srv.send(400, "text/plain", "JSON"); return; }
    const int r = gardeEssai(d["defi"] | "", d["rep"] | "");
    if (r == 200) envoyerJeton(srv);
    srv.sendHeader("Cache-Control", "no-store"); srv.send(r, "text/plain", r == 200 ? "OK" : r == 429 ? "attendre" : "refus");
  });
}
