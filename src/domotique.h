// Home Assistant : noms dans la langue de l'utilisateur, diagnostics, lien vers l'appli, redémarrage. Inclus par reseau.h.
// Les options de GlowEyes+ (regard, humeur, réaction, direction) sont dans domotique_plus.h ; sans elles, voir pack_absent.h.
#pragma once
void haPlusAnnoncer(); bool haPlusRecu(const String& cle, const String& v); void haPlusBoucle();
// Langue choisie à la première annonce, puis gardée : un téléphone réglé dans une autre langue ne doit pas renommer les options des automatisations.
static uint8_t haLangue = 0;
static void haLangueLire() {
  haLangue = prefs.getUChar("ha_langue", 0); if (haLangue || !langue) return;
  haLangue = langue; prefs.putUChar("ha_langue", haLangue);
}
static const char* tr(const char* fr, const char* en) { return haLangue == 2 ? en : fr; }
static const char* const HA_MOTS[][2] = {{"brun", "brown"}, {"noisette", "hazel"}, {"vert", "green"}, {"bleu", "blue"}, {"gris", "grey"}, {"rose", "pink"}, {"or", "gold"},
  {"personnalisée", "custom"}, {"arc-en-ciel", "rainbow"}, {"fixe", "steady"}, {"pulsation", "pulse"}, {"clignote", "blink"}, {"scintille", "twinkle"},
  {"calme", "calm"}, {"vif", "lively"}, {"réaliste", "realistic"}};
static const char* haMot(const char* m) { if (haLangue == 2) for (auto& w : HA_MOTS) if (!strcmp(m, w[0])) return w[1]; return m; }         // vers Home Assistant
static const char* haClef(const char* m) { for (auto& w : HA_MOTS) if (!strcmp(m, w[1])) return w[0]; return m; }                            // et retour : les deux langues sont comprises
static void haEffet(JsonDocument& d, const char* (*f)(const char*), const char* cle) {
  const char* a = d[cle] | (const char*)nullptr; if (!a) return; const char* b = f(a); if (b != a) d[cle] = b;
}

static void annoncerDiag(const char* nom, const char* cle, const char* modele, const char* classe, const char* unite, const char* icone, bool montre = true) {
  JsonDocument d; appareil(d, nom, cle); d["stat_t"] = BASE + "/diag"; d["val_tpl"] = modele; d["ent_cat"] = "diagnostic";
  if (classe) d["dev_cla"] = classe; if (unite) { d["unit_of_meas"] = unite; d["stat_cla"] = "measurement"; } if (icone) d["icon"] = icone;
  if (!montre) d["en"] = false; annoncer("sensor", cle, d);              // caché au départ : à activer dans Home Assistant si on le veut
}
static uint32_t tDiag = 0, tHaRefaire = 0, tHaRedemarrer = 0;
static void etatDiag() {                                                // au branchement, puis toutes les 5 minutes
  if (!mqtt.connected()) return; tDiag = millis() | 1; extern float imagesParSeconde; static time_t depuis = 0;
  if (!depuis && heureConnue()) depuis = time(nullptr) - millis() / 1000;
  JsonDocument d; d["wifi"] = WiFi.RSSI(); d["ip"] = WiFi.localIP().toString(); d["ips"] = lroundf(imagesParSeconde); if (depuis) d["depuis"] = depuis;
  publier(BASE + "/diag", d);
}
static void haAnnoncer() {
  annoncerDiag(tr("Signal WiFi", "WiFi signal"), "signal", "{{ value_json.wifi }}", "signal_strength", "dBm", nullptr);
  annoncerDiag(tr("Adresse IP", "IP address"), "ip", "{{ value_json.ip }}", nullptr, nullptr, "mdi:ip-network-outline");
  annoncerDiag(tr("Dernier démarrage", "Last boot"), "depuis", "{{ as_datetime(value_json.depuis) if value_json.depuis is defined else None }}", "timestamp", nullptr, nullptr);
  annoncerDiag(tr("Images par seconde", "Frames per second"), "ips", "{{ value_json.ips }}", nullptr, "fps", "mdi:speedometer", false);
  { JsonDocument d; appareil(d, tr("Redémarrer", "Restart"), "redemarrer"); d["cmd_t"] = BASE + "/redemarrer"; d["dev_cla"] = "restart"; d["ent_cat"] = "config"; annoncer("button", "redemarrer", d); }
  for (const char* t : {"/redemarrer", "/plus/+/set"}) mqtt.subscribe((BASE + t).c_str());
  mqtt.subscribe("homeassistant/status");                               // Home Assistant redémarre : tout lui est redonné
  haPlusAnnoncer(); etatDiag();
}
static bool haRecu(const String& s, const String& v) {
  if (s == "homeassistant/status") { if (v == "online" && millis() - tDiag > 15000) tHaRefaire = (millis() + 3000 + (esp_random() & 4095)) | 1; return true; }
  if (s == BASE + "/redemarrer") { if (!paMiseAJour()) tHaRedemarrer = millis() | 1; return true; }
  const String p = BASE + "/plus/"; if (s.startsWith(p) && s.endsWith("/set")) { haPlusRecu(s.substring(p.length(), s.length() - 4), v); return true; }
  return false;
}
static void haBoucle() {
  if (tHaRedemarrer && millis() - tHaRedemarrer > 1500) { mqtt.publish((BASE + "/dispo").c_str(), "offline", true); mqtt.disconnect(); delay(100); ESP.restart(); }
  if (!mqtt.connected() || phaseHA) return;
  if (tHaRefaire && (int32_t)(millis() - tHaRefaire) >= 0) { tHaRefaire = 0; annoncerTout(); }
  if (tDiag && millis() - tDiag > 300000) etatDiag();
  haPlusBoucle();
}
