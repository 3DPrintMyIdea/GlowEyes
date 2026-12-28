// Mise à jour automatique (interrupteur de l'appli, éteint par défaut) et vérification comptée une fois par jour.
#pragma once
#include <stdint.h>
static constexpr uint32_t AUTO_ATTENTE_J = 2;          // jours entre la découverte d'une version et son installation : le temps d'en retirer une mauvaise
static constexpr uint8_t  AUTO_ESSAIS = 3;             // essais par version, un par jour au plus

// jour : nombre de jours depuis 1970, 0 si l'heure est inconnue
static bool autoCompter(uint32_t jour, uint32_t dernier) { return jour && jour != dernier; }
static bool autoPermis(uint32_t jour, uint32_t vue, uint32_t essai, uint8_t essais) {
  return jour && vue && jour >= vue + AUTO_ATTENTE_J && jour != essai && essais < AUTO_ESSAIS;
}
// Moment calme : personne sur l'appli depuis 10 min, et yeux éteints, ou allumage récent (moins de 10 min), ou nuit (2 h à 5 h)
static bool autoCalme(bool yeux, uint32_t allumeS, int heure, uint32_t appliS) {
  return appliS >= 600 && (!yeux || allumeS < 600 || (heure >= 2 && heure < 5));
}
