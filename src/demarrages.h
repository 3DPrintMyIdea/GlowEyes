#pragma once
// Derniers démarrages, gardés en flash : dit ce qui a arrêté la carte, même quand personne ne regardait. Vus dans l'appli et dans /etat.
#include <esp_core_dump.h>
#include <esp_wifi.h>
struct Demarrage { uint8_t raison, duree, mem, signal; };             // ce qui l'a lancé ; puis ce qu'il a tenu : rang dans DM_S, mémoire au plus bas (Ko), signal du WiFi maison (-dBm, 0 = pas relié)
static const int DM_N = 8; static const uint32_t DM_S[] = {0, 15, 30, 60, 120, 300, 600, 1800, 3600, 21600, 86400};
static Demarrage DM[DM_N] = {}; static String panne;                    // panne : tâche et adresses du dernier plantage, à décoder avec le .elf de la version
static bool dmOn = false;
void demarrageNoter() {
  const uint8_t r = esp_reset_reason(); prefs.getBytes("r_dem", DM, sizeof DM); panne = prefs.getString("r_panne", "");
  if (r == ESP_RST_DEEPSLEEP) return;                                  // sommeil voulu : rien à noter
  memmove(DM + 1, DM, sizeof DM - sizeof DM[0]); DM[0] = {r, 0, 0, 0}; prefs.putBytes("r_dem", DM, sizeof DM); dmOn = true;
  if (r < ESP_RST_PANIC || r > ESP_RST_WDT) return;
  auto* s = (esp_core_dump_summary_t*)malloc(sizeof(esp_core_dump_summary_t)); if (!s) return;
  if (esp_core_dump_get_summary(s) == ESP_OK) {
    panne = String(VERSION_RENNE) + " " + s->exc_task + " " + String(s->exc_pc, HEX);
#if CONFIG_IDF_TARGET_ARCH_RISCV
    panne += " " + String(s->ex_info.ra, HEX);
#else
    for (uint32_t i = 0; i < s->exc_bt_info.depth && i < 8; i++) panne += " " + String(s->exc_bt_info.bt[i], HEX);
#endif
    prefs.putString("r_panne", panne);
  }
  free(s);
}
void demarrageSuivre() {                                                // une dizaine d'écritures en flash par démarrage, au plus
  if (!dmOn || DM[0].duree + 1 >= (int)(sizeof DM_S / sizeof DM_S[0]) || millis() / 1000 < DM_S[DM[0].duree + 1]) return;
  DM[0].duree++; DM[0].mem = min<uint32_t>(255, ESP.getMinFreeHeap() / 1024); DM[0].signal = reseauConnecte() ? constrain(-WiFi.RSSI(), 1, 120) : 0;
  prefs.putBytes("r_dem", DM, sizeof DM);
}
void remplirDemarrages(JsonDocument& d) {                               // le plus récent d'abord : [raison, secondes tenues au moins, Ko au plus bas, signal]
  JsonArray a = d["demarrages"].to<JsonArray>();
  for (const Demarrage& x : DM) if (x.raison) { JsonArray b = a.add<JsonArray>(); b.add(x.raison); b.add(DM_S[x.duree]); b.add(x.mem); b.add(-x.signal); }
  if (panne.length()) d["panne"] = panne;
  d["memoire_min"] = ESP.getMinFreeHeap();
}

// Réglage « WiFi économe » : radio à 8,5 dBm au lieu de 20. Les pointes de courant de l'émission font redémarrer une carte mal alimentée.
bool radioEcoVoulu = false;
void radioPuissance() {                                                 // après chaque démarrage du WiFi
  static int8_t origine = 0; if (!origine && esp_wifi_get_max_tx_power(&origine) != ESP_OK) { origine = 0; return; }
  esp_wifi_set_max_tx_power(radioEcoVoulu ? 34 : origine);
}
