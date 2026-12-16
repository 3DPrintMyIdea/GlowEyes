// Mention de l'auteur : c'est la « Required Notice » de la licence PolyForm Noncommercial (voir LICENSE).
// Elle s'affiche au démarrage sur les yeux, en bas de l'appli, dans Home Assistant et sur le port série.
// Author credit: this is the "Required Notice" of the PolyForm Noncommercial licence (see LICENSE).
// Removing or changing it breaks the build on purpose: keep it as is in any copy or fork.
#pragma once
#include <stdint.h>

#define CREDIT_AUTEUR "3DPrint My Idea"
#define CREDIT_SITE   "https://3dprintmyidea.fr"
#define CREDIT_MW     "https://makerworld.com/en/@3DPrintMyIDea"
#define CREDIT_LIGNE  "GlowEyes by " CREDIT_AUTEUR
#define LOGO_EMPREINTE_ATTENDUE   0xd510ad41u      // logo.h (écran de démarrage)
#define CREDIT_EMPREINTE_ATTENDUE 0x53ca15b3u

constexpr uint32_t creditEmpreinte(const char* s) {
  uint32_t h = 2166136261u;
  for (; *s; ++s) h = (h ^ uint8_t(*s)) * 16777619u;
  return h;
}
constexpr uint32_t logoEmpreinte(const uint8_t* d, unsigned n) { uint32_t h = 2166136261u; for (unsigned i = 0; i < n; ++i) h = (h ^ d[i]) * 16777619u; return h; }
constexpr bool creditContenu(const char* texte, const char* motif) {
  for (; *texte; ++texte) {
    const char *a = texte, *b = motif;
    while (*b && *a == *b) { ++a; ++b; }
    if (!*b) return true;
  }
  return false;
}

static_assert(creditEmpreinte(CREDIT_AUTEUR "|" CREDIT_SITE "|" CREDIT_MW "|" CREDIT_LIGNE) == CREDIT_EMPREINTE_ATTENDUE,
              "Required Notice (LICENSE): keep the 3DPrint My Idea credit as is / garder la mention 3DPrint My Idea telle quelle");
