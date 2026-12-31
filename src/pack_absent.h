// Version gratuite : les options de GlowEyes+ ne sont pas dans ce programme. L'appli en montre la liste, et la clé fait télécharger la version qui les contient.
#pragma once
static constexpr bool packOuvert = false; static constexpr int16_t angleG = 0, angleD = 0;
bool accesMasques() { return false; }
bool reglagesVerrouilles() { return false; }
void packEtat() {}
void tablesPreter() {}                                                 // cette version a assez de mémoire
bool mireVisible() { return false; }
void memoireRendre() {}                                                // pas de tables à rendre ici
void packCharger() { licenceCharger(); }
// Home Assistant : les entités de GlowEyes+ disparaissent au retour sur cette version.
void haPlusAnnoncer() { for (const char* c : {"regard", "humeur", "direction"}) retirer("select", c); retirer("sensor", "cours"); retirer("notify", "reaction"); }
bool haPlusRecu(const String&, const String&) { return false; }
void haPlusBoucle() {}
static void commandePack(JsonVariantConst) {}
static void commandeAngle(int, int, int) {}
void remplirPack(JsonObject d) {
  remplirLicence(d); d["ok"] = false; d["qr"] = false;
  for (const char* n : {"chat", "dragon", "chevre", "coeur", "etoile", "hypnose", "robot", "gecko", "poulpe", "givre", "lune", "braise", "galaxie", "flamme", "engrenage", "vampire", "soif", "fantome", "zombie", "loup", "sorciere", "cousu"}) d["regards"].add(n);
  for (const char* n : {"aucune", "fache", "triste", "joyeux", "endormi", "surpris", "effraye", "mefiant", "curieux", "amoureux", "etourdi", "auto", "sequence"}) d["humeurs"].add(n);
  d["iris"] = d["pupille"] = d["regard"] = 100; for (const char* n : {"oeil", "x", "y", "lh", "lb", "lp", "la", "humeur", "cours"}) d[n] = 0;
  d["vairon"] = d["fond"] = d["led"] = false; d["sourcils"] = true; d["broche"] = PIN_NEZ; d["pas"] = -1;
  d["seq"]["m"] = false; d["seq"]["max"] = 0; d["seq"]["e"].to<JsonArray>(); d["c"]["r"] = 70; d["c"]["g"] = 130; d["c"]["b"] = 200;
}
