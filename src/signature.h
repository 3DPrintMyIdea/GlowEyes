// Origine des mises à jour en ligne : chaque version publiée est signée par l'atelier avec une clé gardée hors de GitHub.
// La carte recalcule l'empreinte du programme reçu et la compare à la signature (ECDSA P-256) avant de démarrer dessus.
// Un compte GitHub volé ne suffit donc pas à installer un faux programme tout seul chez les gens.
// Ce qui est signé : « GlowEyes|<carte>|<version>|<sha256 du .bin> ».
// Même règle pour un fichier .bin envoyé à la main depuis l'appli (FichierSigne, plus bas), mais là toujours exigée.
#pragma once
#include <esp_partition.h>
#include <mbedtls/base64.h>
#include <mbedtls/md.h>
#include <mbedtls/pk.h>
#include "cles_publiques.h"

enum Origine : uint8_t { ORIGINE_INCONNUE, ORIGINE_VERIFIEE, ORIGINE_SANS_SIGNATURE, ORIGINE_FAUSSE };

static bool empreinteFlash(const esp_partition_t* p, size_t n, uint8_t sha[32]) {   // relue dans la flash : ce qui démarrera vraiment
  if (!p || !n || n > p->size) return false;
  uint8_t bloc[512];
  mbedtls_md_context_t c; mbedtls_md_init(&c);
  bool ok = mbedtls_md_setup(&c, mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), 0) == 0 && mbedtls_md_starts(&c) == 0;
  for (size_t i = 0; ok && i < n; i += sizeof bloc) {
    const size_t k = min(sizeof bloc, n - i);
    ok = esp_partition_read(p, i, bloc, k) == ESP_OK && mbedtls_md_update(&c, bloc, k) == 0;
  }
  ok = ok && mbedtls_md_finish(&c, sha) == 0;
  mbedtls_md_free(&c);
  return ok;
}

static bool signatureValable(const char* carte, const String& version, const uint8_t sha[32], const uint8_t* s, size_t ns) {
  uint8_t h[32];
  String m = String("GlowEyes|") + carte + "|" + version + "|";
  for (int i = 0; i < 32; i++) { char b[3]; snprintf(b, sizeof b, "%02x", sha[i]); m += b; }
  if (mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), (const uint8_t*)m.c_str(), m.length(), h)) return false;
  for (const char* pem : CLES_PUBLIQUES) {
    mbedtls_pk_context k; mbedtls_pk_init(&k);
    const bool ok = mbedtls_pk_parse_public_key(&k, (const uint8_t*)pem, strlen(pem) + 1) == 0
                 && mbedtls_pk_verify(&k, MBEDTLS_MD_SHA256, h, sizeof h, s, ns) == 0;
    mbedtls_pk_free(&k);
    if (ok) return true;
  }
  return false;
}

static Origine origineVerifier(const char* carte, const String& version, const uint8_t sha[32], const String& signature) {   // signature en base64 (.json)
  if (!signature.length()) return ORIGINE_SANS_SIGNATURE;
  uint8_t s[80]; size_t ns = 0;                                          // signature P-256 en DER : 72 octets au plus
  if (mbedtls_base64_decode(s, sizeof s, &ns, (const uint8_t*)signature.c_str(), signature.length())) return ORIGINE_FAUSSE;
  return signatureValable(carte, version, sha, s, ns) ? ORIGINE_VERIFIEE : ORIGINE_FAUSSE;
}

// Un fichier .bin publié se termine par 128 octets de signature : « GLOWSIG1 », carte (16), version (24), longueur (1), signature DER (79).
// Elle porte sur tout ce qui précède. Envoyé depuis l'appli, le fichier est contrôlé au fil de la réception ; sans signature valable
// pour cette carte, il est refusé. Pour mettre son propre programme, il faut reflasher la carte par son port USB.
static constexpr size_t SIG_BLOC = 128;
class FichierSigne {
  mbedtls_md_context_t c; bool ouvert = false, sain = false; uint8_t fin_[SIG_BLOC]; size_t n = 0;
  void hacher(const uint8_t* d, size_t l) { if (l && sain) sain = mbedtls_md_update(&c, d, l) == 0; }
  static String champ(const uint8_t* d, size_t l) { String s; for (size_t i = 0; i < l && d[i]; i++) s += (char)d[i]; return s; }
public:
  String carte, version;
  void debut() {
    fermer(); mbedtls_md_init(&c); ouvert = true; n = 0; carte = version = "";
    sain = mbedtls_md_setup(&c, mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), 0) == 0 && mbedtls_md_starts(&c) == 0;
  }
  void suite(const uint8_t* d, size_t l) {                               // garde toujours les 128 derniers octets de côté
    const size_t sort = n + l > SIG_BLOC ? n + l - SIG_BLOC : 0, a = min(sort, n), b = sort - a;
    hacher(fin_, a); memmove(fin_, fin_ + a, n - a); n -= a;
    hacher(d, b); memcpy(fin_ + n, d + b, l - b); n += l - b;
  }
  Origine fin(const char* laCarte) {
    uint8_t sha[32];
    const bool ok = sain && mbedtls_md_finish(&c, sha) == 0;
    fermer();
    if (n != SIG_BLOC || memcmp(fin_, "GLOWSIG1", 8)) return ORIGINE_SANS_SIGNATURE;
    carte = champ(fin_ + 8, 16); version = champ(fin_ + 24, 24);
    const size_t l = fin_[48];
    if (!ok || !l || l > SIG_BLOC - 49) return ORIGINE_FAUSSE;
    return signatureValable(carte.c_str(), version, sha, fin_ + 49, l) && carte == laCarte ? ORIGINE_VERIFIEE : ORIGINE_FAUSSE;
  }
  void fermer() { if (ouvert) mbedtls_md_free(&c); ouvert = sain = false; }
};
