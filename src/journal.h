#pragma once
// Dernières lignes du journal, gardées dans la petite mémoire RTC : elles survivent à un plantage et à un redémarrage, pas à une coupure de courant.
// Lues par l'appli (/journal, appareil appairé seulement) pour « Envoyer un diagnostic ». Rien ne part sans un appui.
static const uint32_t JR_MAGIE = 0x4A524E31; static const uint16_t JR_T = 1600;
struct JrMem { uint32_t magie; uint16_t pos, plein; char t[JR_T]; };
RTC_NOINIT_ATTR static JrMem JR;
struct Journal : public Print {
  portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED; bool debut = true;
  void ranger(const char* b, size_t n) {
    portENTER_CRITICAL(&verrou);
    for (size_t i = 0; i < n; i++) { if (b[i] == '\r') continue; JR.t[JR.pos] = b[i]; if (++JR.pos >= JR_T) { JR.pos = 0; JR.plein = 1; } }
    portEXIT_CRITICAL(&verrou);
  }
  void ouvrir(int raison) {                                             // au démarrage, avant la première ligne
    if (JR.magie != JR_MAGIE || JR.pos >= JR_T || JR.plein > 1) { memset(&JR, 0, sizeof JR); JR.magie = JR_MAGIE; }
    char l[48]; const int n = snprintf(l, sizeof l, "\n=== démarrage, cause %d\n", raison); ranger(l, min<int>(n, sizeof l - 1)); debut = true;
  }
  size_t write(uint8_t c) override { return write(&c, 1); }
  size_t write(const uint8_t* b, size_t n) override {
    Serial.write(b, n); if (!n) return 0;
    if (debut) { char h[14]; const int k = snprintf(h, sizeof h, "%lu ", (unsigned long)(millis() / 1000)); ranger(h, min<int>(k, sizeof h - 1)); }
    ranger((const char*)b, n); debut = b[n - 1] == '\n'; return n;
  }
  String lire() {                                                       // de la plus ancienne ligne entière à la plus récente
    String s; if (JR.magie != JR_MAGIE) return s; s.reserve(JR_T + 1); bool saute = JR.plein;
    for (uint16_t k = 0, n = JR.plein ? JR_T : JR.pos; k < n; k++) { const char c = JR.t[JR.plein ? (JR.pos + k) % JR_T : k]; if (saute) { if (c == '\n') saute = false; } else if (c) s += c; }
    return s;
  }
};
static Journal JRN;
