// Styles d'yeux « manga » (A.style 1) et « chibi » (A.style 2) : formes vectorielles calculées au pixel, antialiasées,
// sans texture (même dessin que outils/kawaii_planche.py). Inclus par main.cpp, après le rendu réaliste.
//   manga : blanc d'œil, grand iris ovale en dégradé (sombre en haut, clair en bas), pupille, gros reflets
//   chibi : œil sombre et brillant qui remplit la fenêtre, lueur colorée en bas, reflets et étincelle
// Expressions : « ^ ^ » quand il est content (réveil), clin d'œil = œil gauche en « ^ » et cœur dans l'œil droit.
// Calcul en entiers (le C3 n'a pas de flottant matériel), par segments : entre les bords des formes, une ligne est d'une seule couleur
// et se remplit d'un coup ; seuls les bords sont calculés au pixel. Lignes partagées entre les deux cœurs quand il y en a deux.
#pragma once
void couleurYeux(uint8_t* c);

// Ellipse antialiasée : couverture 0..256 du pixel (x, y). e = (dx/rx)² + (dy/ry)², 65536 au bord.
struct Ell { int16_t cx, cy, bx, by, rm; int32_t kx, ky; };
static void ellInit(Ell& e, int cx, int cy, int rx, int ry) {
  e.cx = cx; e.cy = cy; e.bx = 2 * rx + 4; e.by = 2 * ry + 4; e.rm = (rx + ry) / 2;
  e.kx = 4194304 / (rx * rx); e.ky = 4194304 / (ry * ry);
}
static inline int ellE(const Ell& e, int dx2, int dy2) { return (dx2 * dx2 * e.kx + dy2 * dy2 * e.ky) >> 8; }
static inline int ellCov(const Ell& e, int x, int y) {
  const int dx2 = 2 * (x - e.cx) + 1, dy2 = 2 * (y - e.cy) + 1;
  if (dx2 > e.bx || dx2 < -e.bx || dy2 > e.by || dy2 < -e.by) return 0;
  const int d4 = ((ellE(e, dx2, dy2) - 65536) * e.rm) >> 15;          // distance au bord, en quarts de pixel
  return d4 <= -2 ? 256 : d4 >= 2 ? 0 : 128 - d4 * 64;
}
static inline void mel(int& r, int& g, int& b, int cr, int cg, int cb, int a) {   // a : 0..256
  r += (cr - r) * a >> 8; g += (cg - g) * a >> 8; b += (cb - b) * a >> 8;
}
static inline int couvLigne(int d4) { return d4 <= -2 ? 256 : d4 >= 2 ? 0 : 128 - d4 * 64; }

static const int KW_RY_MAX = 106;
struct Kawaii {
  uint8_t chibi, content, coeur;          // chibi : l'œil remplit l'écran jusqu'au bord, sans contour (scl ne sert qu'au manga)
  int sens, ix, iy, yh4, yb4;
  Ell scl, iris, contour, pup, lobeG, lobeD, hl1, hl2;
  int cx0, cy0, hk;                       // cœur : centre, taille
  int sx, sy, etoile;                     // étincelle
  uint8_t paup[3], cil[3], blanc[3], cont[3], pupc[3], coeurc[3];
  uint8_t ir[2 * KW_RY_MAX + 1][3];       // couleur de l'iris par ligne (dégradé vertical)
  int iy0, nIr;
} K;

static void degrade(int n, const uint8_t* h, const uint8_t* m, const uint8_t* b) {   // haut -> milieu (55 %) -> bas
  for (int v = 0; v < n; v++) {
    const int t = v * 256 / (n - 1);
    for (int i = 0; i < 3; i++)
      K.ir[v][i] = t < 141 ? h[i] + (m[i] - h[i]) * t / 141 : m[i] + (b[i] - m[i]) * (t - 141) / 115;
  }
}

// ^ : arc épais à bouts ronds (sourire des yeux) + joue rosée
static inline int couvArc(int x, int y) {
  const int dx2 = 2 * (x - 120) + 1, dy2 = 2 * (y - 155) + 1, R = 71;
  int c = 0;
  if (dy2 < 0 && (dx2 < 0 ? -dx2 : dx2) * 342 < -dy2 * 940) {           // partie haute de l'arc (de 200° à 340°)
    const int dr4 = ((dx2 * dx2 + dy2 * dy2) - 4 * R * R) / (2 * R);   // écart au rayon, en quarts de pixel
    c = couvLigne((dr4 < 0 ? -dr4 : dr4) - 30);                        // demi-épaisseur 7,5 px
  }
  for (int k = -1; k <= 1; k += 2) {                                   // bouts ronds, pile aux extrémités de l'arc
    const int ex2 = 2 * (x - (120 + k * 67)) + 1, ey2 = 2 * (y - 131) + 1;
    if (ex2 > 20 || ex2 < -20 || ey2 > 20 || ey2 < -20) continue;
    const int d2 = ex2 * ex2 + ey2 * ey2;                              // (2 x distance)²
    c = max(c, d2 < 196 ? 256 : d2 > 256 ? 0 : (256 - d2) * 256 / 60);
  }
  return c;
}

static const int KW_CIL = 48;             // trait de cils : 12 px
static uint8_t KW_TRAME[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};   // tramage du dégradé : pas de bandes en 16 bits (non const : en RAM)
static inline uint16_t pkTrame(int r, int g, int b, int x, int y) {
  const int dt = KW_TRAME[(y & 3) * 4 + (x & 3)];
  return pk(min(255, r + (dt >> 1)), min(255, g + (dt >> 2)), min(255, b + (dt >> 1)));
}

// Couleur de l'œil au pixel, sans les paupières. ai : part de l'iris (tramée ensuite)
static void IRAM_ATTR contenuKw(int x, int y, int& r, int& g, int& b, int& ai) {
  const int v = y - K.iy0, as = K.chibi ? 256 : ellCov(K.scl, x, y);
  r = K.blanc[0]; g = K.blanc[1]; b = K.blanc[2]; ai = 0;
  if (as) {                                                            // découpé par son contour : l'iris ne déborde jamais sur la paupière quand il regarde en bas
    if (!K.chibi) { const int a = ellCov(K.contour, x, y); if (a) mel(r, g, b, K.cont[0], K.cont[1], K.cont[2], a); }
    if ((unsigned)v < (unsigned)K.nIr) { ai = ellCov(K.iris, x, y); if (ai) mel(r, g, b, K.ir[v][0], K.ir[v][1], K.ir[v][2], ai); }
    if (K.coeur) {                                                     // pupille en cœur : deux lobes + pointe
      int a = max(ellCov(K.lobeG, x, y), ellCov(K.lobeD, x, y));
      const int dx = x - K.cx0, dy = y - K.cy0, adx = dx < 0 ? -dx : dx;
      if (dy * 1000 >= 154 * K.hk) {                                   // pointe : côtés à 45° tangents aux lobes
        if (dy < K.hk) a = max(a, couvLigne((adx + dy - K.hk * 957 / 1000) * 181 >> 6));     // distance au côté, en quarts
      } else if (dy * 5 > -K.hk && adx * 100 < 45 * K.hk) a = 256;     // entre les lobes
      if (a) mel(r, g, b, K.coeurc[0], K.coeurc[1], K.coeurc[2], a);
    } else if (!K.chibi) { const int a = ellCov(K.pup, x, y); if (a) mel(r, g, b, K.pupc[0], K.pupc[1], K.pupc[2], a); }
    { const int a = max(ellCov(K.hl1, x, y), ellCov(K.hl2, x, y)); if (a) mel(r, g, b, 255, 255, 255, a); }
    if (K.etoile) {                                                    // étincelle à 4 branches (deux losanges fins)
      const int dx = x - K.sx, dy = y - K.sy, ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
      if (ax < 16 && ay < 16) {
        const int d1 = (ax * 14 + ay * 4 - 56) * 4 / 15, d2 = (ax * 4 + ay * 14 - 56) * 4 / 15;
        const int a = max(couvLigne(d1), couvLigne(d2));
        if (a) mel(r, g, b, 255, 255, 255, a);
      }
    }
  }
  if (as < 256) { mel(r, g, b, K.paup[0], K.paup[1], K.paup[2], 256 - as); ai = ai * as >> 8; }
}
// Paupières par-dessus : ombre, trait de cils (antialiasé des deux côtés), bord bas
static inline uint16_t paupieresKw(int r, int g, int b, int ai, int x, int y, int qh, int qb) {
  if (qh > -92 && !K.chibi) {                                          // ombre douce sous les cils
    const int s = -qh; if (s >= 0) { const int o = 128 + (OMBRE[s] >> 1); r = r * o >> 8; g = g * o >> 8; b = b * o >> 8; }
  }
  if (qh > -2) {
    mel(r, g, b, K.cil[0], K.cil[1], K.cil[2], couvLigne(-qh));
    if (qh > KW_CIL - 2) mel(r, g, b, K.paup[0], K.paup[1], K.paup[2], couvLigne(KW_CIL - qh));
  }
  if (qb > -2) mel(r, g, b, K.paup[0], K.paup[1], K.paup[2], couvLigne(-qb));
  return ai ? pkTrame(r, g, b, x, y) : pk(r, g, b);
}

// Colonnes [a, b) d'une ligne où un bord de forme passe (1 px de marge) ; ailleurs, la couleur ne change pas.
struct Bords { int16_t a[16], b[16]; int n; void add(int de, int a2) { de = max(de, 0); a2 = min(a2, 240); if (de < a2) { a[n] = de; b[n++] = a2; } } };
static inline int racine(uint32_t v) { uint32_t s = 0; for (int k = 8; k >= 0; k--) { const uint32_t e = s | (1u << k); if (e * e <= v) s = e; } return s; }
static void IRAM_ATTR bordsEll(Bords& B, const Ell& e, int y) {
  const int dy2 = 2 * (y - e.cy) + 1; if (dy2 > e.by || dy2 < -e.by) return;
  const int dv = 65536 / e.rm + 3, k = dy2 * dy2 * e.ky, qo = (65536 + dv) * 256 - k, qi = (65536 - dv) * 256 - k;   // le fondu va de 1 - 1/rm à 1 + 1/rm
  if (qo <= 0) return;
  const int wo = racine(qo / e.kx) / 2 + 2, wi = qi > 0 ? racine(qi / e.kx) / 2 - 2 : 0;
  if (wi <= 0) { B.add(e.cx - wo, e.cx + wo); return; }
  B.add(e.cx - wo, e.cx - wi); B.add(e.cx + wi, e.cx + wo);
}

static void IRAM_ATTR bandeKawaii(uint16_t* buf, int oy, int fin, int x0, int larg) {   // x0 : première colonne du tampon, large de larg
  const uint16_t peau = pk(K.paup[0], K.paup[1], K.paup[2]);
  const int clairH = K.chibi ? -2 : -92;                               // paupière haute sans effet jusque-là
  for (int y = oy; y < fin; y++) {
    uint16_t* ligne = buf + (y - oy) * larg - x0;
    const int xa = XA[y], xb = XB[y], yc4 = 4 * y + 2;
    if (K.content) {                                                   // « ^ ^ »
      const bool arc = y > 72 && y < 144;
      if (!arc && y <= 180) { for (int x = xa; x < xb; x++) ligne[x] = peau; continue; }
      for (int x = xa; x < xb; x++) {
        int r = K.paup[0], g = K.paup[1], b = K.paup[2];
        if (y > 180) {                                                 // joue rosée, très douce
          const int dx2 = 2 * (x - 120) + 1, dy2 = 2 * (y - 214) + 1;
          const int e = (dx2 * dx2 * 856 + dy2 * dy2 * 7282) >> 8;     // rx 70, ry 24
          if (e < 65536) mel(r, g, b, 255, 130, 150, (65536 - e) * 90 >> 16);
        } else { const int a = couvArc(x, y); if (a) mel(r, g, b, K.cil[0], K.cil[1], K.cil[2], a); }
        ligne[x] = pk(r, g, b);
      }
      continue;
    }
    const int h0 = K.yh4 - yc4, b0 = yc4 - K.yb4;                      // qh = h0 - creux : au-dessus du bord haut ; qb = b0 - creux : sous le bord bas
    const int cMax = max(PROF4[xa], PROF4[xb - 1]), cMin = PROF4[120];
    if (h0 - cMax > KW_CIL + 2 || b0 - cMax > 2) { for (int x = xa; x < xb; x++) ligne[x] = peau; continue; }   // ligne entière sous une paupière
    const bool libre = h0 - cMin <= clairH && b0 - cMin <= -2;         // aucune paupière sur cette ligne
    Bords B; B.n = 0;
    bordsEll(B, K.iris, y); bordsEll(B, K.hl1, y); bordsEll(B, K.hl2, y);
    if (!K.chibi) { bordsEll(B, K.scl, y); bordsEll(B, K.contour, y); if (!K.coeur) bordsEll(B, K.pup, y); }
    if (K.coeur && y > K.cy0 - K.hk && y < K.cy0 + K.hk + 3) B.add(K.cx0 - K.hk - 3, K.cx0 + K.hk + 4);
    if (K.etoile && y > K.sy - 16 && y < K.sy + 16) B.add(K.sx - 16, K.sx + 17);
    for (int x = xa; x < xb;) {
      int bout = xb; bool bord = false;
      for (int k = 0; k < B.n; k++) {
        if (B.b[k] <= x) continue;
        if (B.a[k] <= x) { if (!bord) { bord = true; bout = B.b[k]; } else bout = max<int>(bout, B.b[k]); }
        else if (!bord) bout = min<int>(bout, B.a[k]);
      }
      bout = min(bout, xb);
      int r, g, b, ai;
      if (bord) {
        for (; x < bout; x++) {
          const int p4 = PROF4[x], qh = h0 - p4, qb = b0 - p4;
          if (qh > KW_CIL + 2 || qb > 2) { ligne[x] = peau; continue; }
          contenuKw(x, y, r, g, b, ai);
          ligne[x] = paupieresKw(r, g, b, ai, x, y, qh, qb);
        }
        continue;
      }
      contenuKw(x, y, r, g, b, ai);
      uint16_t c[4]; for (int k = 0; k < 4; k++) c[k] = ai ? pkTrame(r, g, b, k, y) : pk(r, g, b);
      if (libre) { for (; x < bout; x++) ligne[x] = c[x & 3]; continue; }
      for (; x < bout; x++) {
        const int p4 = PROF4[x], qh = h0 - p4, qb = b0 - p4;
        ligne[x] = qh > KW_CIL + 2 || qb > 2 ? peau : qh <= clairH && qb <= -2 ? c[x & 3] : paupieresKw(r, g, b, ai, x, y, qh, qb);
      }
    }
  }
}

// Prépare une image (un œil) : sens comme le rendu réaliste (l'avant, vers le nez, est à -x quand sens > 0)
static void preparerKawaii(int sens, float haut, float bas, bool content, bool coeur) {
  const Creature& cr = cre();
  K.chibi = A.style == 2; K.content = content; K.coeur = coeur; K.sens = sens;
  couleurPaupiere(K.paup);
  const uint8_t cil[3] = {40, 26, 30}; memcpy(K.cil, cil, 3);
  uint8_t t[3]; couleurYeux(t);
  if (content) return;
  K.ix = 120 - sens * lroundf(regardX(sens) + (cre().face ? 10 : 0)); K.iy = 120 + lroundf(E.gy) + 6;
  const float pupk = R2.pup / float(cre().pup);
  ellInit(K.scl, 120, 120, 112, 112);
  if (!K.chibi) {
    const uint8_t bl[3] = {255, 255, 255}; memcpy(K.blanc, bl, 3);
    const uint8_t pc[3] = {16, 10, 14};
    for (int i = 0; i < 3; i++) { K.cont[i] = t[i] * 12 / 100; K.pupc[i] = pc[i]; K.coeurc[i] = pc[i]; }
    ellInit(K.iris, K.ix, K.iy, 74, 90); ellInit(K.contour, K.ix, K.iy, 78, 94);
    ellInit(K.pup, K.ix, K.iy, lroundf(34 * pupk), lroundf(40 * pupk));
    uint8_t h[3], m[3], bb[3];
    for (int i = 0; i < 3; i++) { h[i] = t[i] * 18 / 100; m[i] = t[i]; bb[i] = min(255, t[i] * 17 / 10 + 14); }
    K.nIr = 2 * 90 + 1; K.iy0 = K.iy - 90; degrade(K.nIr, h, m, bb);
    K.hk = 46; K.etoile = coeur;
  } else {
    const uint8_t bl[3] = {20, 16, 26}; memcpy(K.blanc, bl, 3);
    for (int i = 0; i < 3; i++) K.coeurc[i] = min(255, t[i] * 19 / 10 + 20);
    ellInit(K.iris, K.ix, K.iy, 96, 104);
    const uint8_t h[3] = {10, 8, 14}, m[3] = {18, 14, 24}; uint8_t bb[3];
    for (int i = 0; i < 3; i++) bb[i] = min(255, t[i] * 15 / 10 + 10);
    K.nIr = 2 * 104 + 1; K.iy0 = K.iy - 104; degrade(K.nIr, h, m, bb);
    K.hk = 58; K.etoile = 1;
  }
  K.cx0 = K.ix; K.cy0 = K.iy + 4;
  ellInit(K.lobeG, K.cx0 - K.hk * 45 / 100, K.cy0 - K.hk / 5, K.hk / 2, K.hk / 2);
  ellInit(K.lobeD, K.cx0 + K.hk * 45 / 100, K.cy0 - K.hk / 5, K.hk / 2, K.hk / 2);
  // Reflets : ceux de la lampe, pas de l'iris. Ils ne suivent qu'une part du regard, comme sur le style réaliste (cre().suivi) ;
  // un peu plus en manga, où l'iris plus petit doit garder le sien
  const float suivi = K.chibi ? cr.suivi : (1 + cr.suivi) / 2;
  const int rx = 120 - sens * lroundf(regardX(sens) * suivi + (cr.face ? 10 : 0)), ry = 126 + lroundf(E.gy * suivi);
  ellInit(K.hl1, rx + 26 * sens, ry - 40, 30, 24);                     // gros reflet, du côté opposé au nez
  ellInit(K.hl2, rx - 30 * sens, ry + 34, 12, 12);
  K.sx = rx - 40 * sens; K.sy = ry - 52;
  K.yh4 = lroundf(4 * (42 + haut * 200 + 0.35f * E.gy)); K.yb4 = lroundf(4 * (250 - bas * 70));
}

static void bandeKawaiiUne(uint16_t* buf, int oy, int fin) { bandeADeux(bandeKawaii, buf, oy, fin, 0, 240); }

void dessinerKawaii(float t) {
  const bool content = E.sourire > 0.55f;
  const float bas = 0.25f * E.paupiere + 0.4f * E.sourire;
  if (E.clin > 0 || (yeuxDeFace() && lroundf(E.gx) != 0)) {            // regard de côté, ou clin d'œil : l'œil gauche se ferme en « ^ », cœur à droite
    deuxImages(bandeKawaii, [&](int k) {
      if (k == 0) preparerKawaii(SENS_G, max(E.paupiere, E.clin), bas + 0.3f * E.clin, content || E.clin > 0.6f, false);
      else preparerKawaii(sensD(), E.paupiere, bas, content, E.clin > 0.15f);
    });
  } else {
    tCalc0 = micros(); preparerKawaii(SENS_G, E.paupiere, bas, content, false);
    envoyerImage(SENS_G, &ecranG, true, bandeKawaiiUne);
  }
}
