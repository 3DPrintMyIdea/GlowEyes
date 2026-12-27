// Images de l'œil calculées par la carte : chaque créature n'apporte que sa formule (quelques dizaines de nombres, textures_oeil.h).
// Calcul fait une seule fois, au choix de la créature, puis rangé dans la partition « spiffs » (128 Ko, inutilisée) et relu en flash ensuite.
#pragma once
#include <esp_partition.h>
#include <esp_rom_crc.h>
#include "textures_oeil.h"

static const int IRIS_D = 2 * TX_R, IRIS_N = IRIS_D * IRIS_D;
static uint8_t IRIS_PLAT[IRIS_D];                                       // secours sans partition : iris uni, sans reflets
struct { const uint8_t *iris = IRIS_PLAT, *cornee = nullptr, *tt = nullptr, *coll = nullptr; int pas = 0; uint32_t ms = 0; bool ok = false; } IM;

static float lisseI(float u) { u = u < 0 ? 0 : u > 1 ? 1 : u; return u * u * (3 - 2 * u); }
static inline uint8_t oct(float v) { return v <= 0 ? 0 : v >= 255 ? 255 : (uint8_t)(v + 0.5f); }

// Le C3 n'a pas de calcul flottant matériel : sinus des fibres en entiers (table, angles en 1/2^32 de tour).
static int16_t* SINUS = nullptr;                                        // 1 tour en 1024 pas, le temps du calcul
static inline int sinus(uint32_t a) { const int i = a >> 22, f = (a >> 14) & 255; return SINUS[i] + (((SINUS[i + 1] - SINUS[i]) * f + 128) >> 8); }
static void ligneIris(const FormuleIris& f, int v, uint8_t* s) {        // motif, x/128
  const float y = v - TX_R + 0.5f, omb = 128 * (f.ombre[0] + f.ombre[1] * lisseI((y / TX_R + f.ombre[2]) / f.ombre[3]));
  struct { uint32_t n, ph; int32_t pente, amp; } b[5]; int nb = 0;
  for (const auto& k : f.fibres) if (k[1] != 0) b[nb++] = {(uint32_t)k[0], (uint32_t)(int64_t)((double)k[2] * 683565275.576), (int32_t)lroundf(k[3] * 10430.378f), (int32_t)lroundf(k[1] * 262144)};
  const float* c[9]; int nc = 0;                                        // cryptes qui touchent cette ligne
  for (const auto& k : f.cryptes) if (k[2] != 0 && fabsf(y - k[1]) < 20) c[nc++] = k;
  for (int u = 0; u < IRIS_D; u++) {
    const int xi = 2 * (u - TX_R) + 1, yi = 2 * (v - TX_R) + 1;
    if (xi * xi + yi * yi > 4 * (TX_R + 2) * (TX_R + 2)) { s[u] = 128; continue; }   // hors de l'iris : jamais affiché
    const float x = xi * 0.5f; const int32_t r = lroundf(sqrtf((float)(xi * xi + yi * yi)) * (32768.f / TX_R)); const uint32_t th = (uint32_t)(int64_t)(atan2f(y, x) * 683565275.576f);
    int32_t fib = 0;                                                    // en 1/2^18
    for (int k = 0; k < nb; k++) fib += (b[k].amp * sinus(b[k].n * th + b[k].ph + (uint32_t)(b[k].pente * r)) + 8192) >> 14;
    float F = omb * (1 + fib * (1 / 262144.f));
    for (int k = 0; k < nc; k++) {
      const float dx = x - c[k][0]; if (dx > 20 || dx < -20) continue;
      const float dy = y - c[k][1]; F *= 1 - c[k][2] * expf(-(dx * dx + dy * dy) / (5.7f * 5.7f));
    }
    s[u] = oct(F);
  }
}
static void ligneReflets(const FormuleIris& f, const uint8_t* co, int v, uint8_t* s) {
  const float dMax = (f.ovale[6] + f.ovale[7]) * (f.ovale[6] + f.ovale[7]), qMax = (f.point[2] + f.point[3]) * (f.point[2] + f.point[3]), halo2 = f.halo[0] > 0 ? 1 / (f.halo[1] * f.halo[1]) : 0;
  const float y = v - TX_R + 0.5f;
  for (int u = co[0]; u <= co[1]; u++) {
    const float x = u - TX_R + 0.5f; const float* e = f.ovale; const float* p = f.point;
    const float a = x - e[0], b = y - e[1], m = (a * e[2] - b * e[3]) / e[4], n = (a * e[3] + b * e[2]) / e[5], d2 = m * m + n * n, dx = x - p[0], dy = y - p[1], q2 = dx * dx + dy * dy;
    float k = 0;
    if (d2 < dMax) k = e[8] * (1 - lisseI((sqrtf(d2) - e[6]) / e[7]));
    if (q2 < qMax) k = max(k, p[4] * (1 - lisseI((sqrtf(q2) - p[2]) / p[3])));
    if (halo2 > 0 && k < f.halo[0]) k = max(k, f.halo[0] * expf(-d2 * halo2));
    s[u - co[0]] = oct(255 * k);
  }
}
static void formeRadiale(const FormuleIris& f, int q, uint8_t* tt, uint8_t* co, uint8_t* li, uint8_t* al) {
  const float r = 2 * sqrtf(q + 0.5f) / TX_R, g = (r - f.coll[1]) / f.coll[2];
  if (tt) *tt = oct(255 * f.fondu[0] * lisseI((r - f.fondu[1]) / f.fondu[2]));
  if (co) *co = f.coll[0] > 0 ? oct(255 * f.coll[0] * expf(-g * g)) : 0;
  if (li) *li = oct(255 * lisseI((r - f.limbe[0]) / f.limbe[1]));
  if (al) *al = oct(255 * (1 - lisseI((r - f.alpha[0]) / f.alpha[1])));
}

void preparerImages(const FormuleIris& f, const uint8_t* co) {
  struct Entete { uint32_t signature, taille, crc, cle; };
  static esp_partition_mmap_handle_t carte = 0; static const uint8_t* zone = nullptr;
  memset(IRIS_PLAT, 128, sizeof(IRIS_PLAT)); IM = {};
  const int nW = co[1] - co[0] + 1, nC = nW * (co[3] - co[2] + 1); const uint32_t taille = IRIS_N + nC + 2 * FORME_IRIS_N;
  const uint32_t sig = esp_rom_crc32_le(esp_rom_crc32_le(IRIS_VERSION, (const uint8_t*)&f, sizeof(f)), co, 4);
  const esp_partition_t* p = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS, nullptr);
  if (!p || p->size < sizeof(Entete) + taille) { Serial.println("Iris : pas de place réservée, iris uni"); return; }
  if (!zone && esp_partition_mmap(p, 0, p->size, ESP_PARTITION_MMAP_DATA, (const void**)&zone, &carte) != ESP_OK) { zone = nullptr; return; }
  auto bon = [&]() {
    Entete e; memcpy(&e, zone, sizeof(e));
    return e.signature == sig && e.taille == taille && e.cle == ~(e.signature ^ e.crc) && esp_rom_crc32_le(0, zone + sizeof(e), taille) == e.crc;
  };
  if (!bon()) {
    const uint32_t t0 = millis(); uint32_t pos = sizeof(Entete), crc = 0; uint8_t l[IRIS_D]; bool ok = true;
    if (!(SINUS = (int16_t*)malloc(1025 * 2))) return;
    for (int i = 0; i <= 1024; i++) SINUS[i] = lroundf(16384 * sinf(i * 0.006135923f));
    ok = esp_partition_erase_range(p, 0, (sizeof(Entete) + taille + 4095) & ~4095u) == ESP_OK;
    auto ranger = [&](int n) { crc = esp_rom_crc32_le(crc, l, n); ok = ok && esp_partition_write(p, pos, l, n) == ESP_OK; pos += n; };
    for (int v = 0; v < IRIS_D && ok; v++) { ligneIris(f, v, l); ranger(IRIS_D); if (!(v & 7)) delay(1); }
    for (int v = co[2]; v <= co[3] && ok; v++) { ligneReflets(f, co, v, l); ranger(nW); if (!(v & 7)) delay(1); }
    for (int k = 0; k < 2; k++) for (int q = 0; q < FORME_IRIS_N && ok;) {
      int n = 0; for (; n < IRIS_D && q < FORME_IRIS_N; n++, q++) formeRadiale(f, q, k ? nullptr : l + n, k ? l + n : nullptr, nullptr, nullptr);
      ranger(n);
    }
    const Entete e = {sig, taille, crc, ~(sig ^ crc)};                  // écrit en dernier : une coupure pendant le calcul le fait refaire
    ok = ok && esp_partition_write(p, 0, &e, sizeof(e)) == ESP_OK;
    IM.ms = millis() - t0; free(SINUS); SINUS = nullptr;
    if (!ok || !bon()) { Serial.println("Iris : écriture impossible, iris uni"); return; }
    Serial.printf("Iris calculé et rangé en %lu ms\n", (unsigned long)IM.ms);
  }
  IM.iris = zone + sizeof(Entete); IM.cornee = IM.iris + IRIS_N; IM.tt = IM.cornee + nC; IM.coll = IM.tt + FORME_IRIS_N; IM.pas = IRIS_D; IM.ok = true;
}
