// Clés PUBLIQUES qui vérifient les mises à jour en ligne (signature.h). Sans danger ici : elles ne permettent pas de signer.
#pragma once
static const char* const CLES_PUBLIQUES[] = {
  // principale
  "-----BEGIN PUBLIC KEY-----\n"
  "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE/EQ0dSuD3AZD8RGna1y//ZOZsC1l\n"
  "AkkBjkc5VIhcgx/UC8zraN3B5CFk4wqW3ks7it3w2VH/t35HYyhdJL9USQ==\n"
  "-----END PUBLIC KEY-----\n"
  ,
  // de secours, gardée hors ligne
  "-----BEGIN PUBLIC KEY-----\n"
  "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEte8kbUBn0DSrEi0t+C2R3jS3rO4p\n"
  "jHMlAXLfppbeSZJL5lu3IEdcv/vBRWgEKehNAqIepVeWeYJftj6FmzZpSQ==\n"
  "-----END PUBLIC KEY-----\n"
  ,
};
