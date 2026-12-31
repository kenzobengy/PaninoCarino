// matematica, costruzione dei modelli, scritte arcade
#include "plat.h"
float sinf(float), cosf(float), atan2f(float, float), sqrtf(float), floorf(float), powf(float, float), fabsf(float);
void *memset(void *, int, __SIZE_TYPE__); void *memcpy(void *, const void *, __SIZE_TYPE__);
#define PI 3.14159265f
#define N(a) ((int)(sizeof(a) / sizeof(a[0])))
static unsigned rs = 12345; static unsigned rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int ri(int n) { return n > 0 ? (int)((rnd() >> 4) % (unsigned)n) : 0; } static float rf(void) { return (rnd() >> 8) / 16777216.f; }
static float mn(float a, float b) { return a < b ? a : b; } static float mx(float a, float b) { return a > b ? a : b; }
static float cl(float x, float a, float b) { return x < a ? a : x > b ? b : x; } static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float smooth(float t) { t = cl(t, 0, 1); return t * t * (3 - 2 * t); }
static float h1(int n) { unsigned x = (unsigned)n * 374761393u + 668265263u; x = (x ^ (x >> 13)) * 1274126177u; return ((x ^ (x >> 16)) & 0xffff) / 65535.f; }
// ---------- matrici 3x4 ----------
static void mid(M34 m) { memset(m, 0, sizeof(M34)); m[0][0] = m[1][1] = m[2][2] = 1; }
static void mmul(M34 r, const M34 a, const M34 b) { M34 t; for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) { t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + (j == 3 ? a[i][3] : 0); } memcpy(r, t, sizeof t); }
static void mtr(M34 m, float x, float y, float z) { M34 t; mid(t); t[0][3] = x; t[1][3] = y; t[2][3] = z; mmul(m, m, t); }
static void msc(M34 m, float x, float y, float z) { M34 t; mid(t); t[0][0] = x; t[1][1] = y; t[2][2] = z; mmul(m, m, t); }
static void mrx(M34 m, float a) { M34 t; float s = sinf(a), c = cosf(a); mid(t); t[1][1] = c; t[1][2] = -s; t[2][1] = s; t[2][2] = c; mmul(m, m, t); }
static void mry(M34 m, float a) { M34 t; float s = sinf(a), c = cosf(a); mid(t); t[0][0] = c; t[0][2] = s; t[2][0] = -s; t[2][2] = c; mmul(m, m, t); }
static void mrz(M34 m, float a) { M34 t; float s = sinf(a), c = cosf(a); mid(t); t[0][0] = c; t[0][1] = -s; t[1][0] = s; t[1][1] = c; mmul(m, m, t); }
// ---------- costruttore ----------
#define MAXV 200000
static V LB[MAXV], EB[40000]; static int nl, ne, emi, mat_; static M34 T;
typedef struct { int n, e; } Mesh; static Mesh MS[64];
static void mstart(void) { nl = ne = emi = mat_ = 0; mid(T); }
static void mend(int s) { MS[s].n = nl; MS[s].e = ne; if (nl + ne > MAXV) { ne = MAXV - nl; MS[s].e = ne; } memcpy(LB + nl, EB, sizeof(V) * ne); g_mesh(s, LB, nl, nl + ne); }
static float P[3], Nn[3];
static void put(float x, float y, float z, float nx, float ny, float nz, U32 c) {
  V *v; if (emi) { if (ne >= N(EB)) return; v = EB + ne++; } else { if (nl >= MAXV) return; v = LB + nl++; }
  v->x = T[0][0] * x + T[0][1] * y + T[0][2] * z + T[0][3]; v->y = T[1][0] * x + T[1][1] * y + T[1][2] * z + T[1][3]; v->z = T[2][0] * x + T[2][1] * y + T[2][2] * z + T[2][3];
  float a = T[0][0] * nx + T[0][1] * ny + T[0][2] * nz, b = T[1][0] * nx + T[1][1] * ny + T[1][2] * nz, d = T[2][0] * nx + T[2][1] * ny + T[2][2] * nz, l = sqrtf(a * a + b * b + d * d); if (l < 1e-6f) l = 1;
  v->nx = (signed char)(a / l * 126); v->ny = (signed char)(b / l * 126); v->nz = (signed char)(d / l * 126); v->mat = (signed char)mat_; v->r = c >> 24; v->g = c >> 16; v->b = c >> 8; v->a = c; }
static U32 mixc(U32 a, U32 b, float t) { U32 r = 0; t = cl(t, 0, 1); for (int i = 0; i < 4; i++) { int s = i * 8; float x = (a >> s) & 255, y = (b >> s) & 255; r |= (U32)(x + (y - x) * t + 0.5f) << s; } return r; }
static U32 mulc(U32 c, float k) { U32 r = c & 255; for (int i = 1; i < 4; i++) { int s = i * 8; float x = ((c >> s) & 255) * k; r |= (U32)(x > 255 ? 255 : x < 0 ? 0 : x) << s; } return r; }
static void quad(const float *a, const float *b, const float *c, const float *d, const float *n, U32 ca, U32 cb, U32 cc, U32 cd) {
#define Q_(p, k) put(p[0], p[1], p[2], n[0], n[1], n[2], k)
  Q_(a, ca); Q_(b, cb); Q_(c, cc); Q_(a, ca); Q_(c, cc); Q_(d, cd); }
// ellissoide: latitudine da la0 a la1 (-1 polo sud, 1 polo nord), colore sfumato dal basso all'alto
static void ell(float cx, float cy, float cz, float rx, float ry, float rz, int seg, int ring, U32 lo, U32 hi, float la0, float la1) {
  for (int i = 0; i < ring; i++) { float a0 = (la0 + (la1 - la0) * i / ring) * PI / 2, a1 = (la0 + (la1 - la0) * (i + 1) / ring) * PI / 2; U32 c0 = mixc(lo, hi, sinf(a0) * 0.5f + 0.5f), c1 = mixc(lo, hi, sinf(a1) * 0.5f + 0.5f);
    for (int j = 0; j < seg; j++) { float b0 = j * 2 * PI / seg, b1 = (j + 1) * 2 * PI / seg; float p[4][3] = { { cosf(a0) * cosf(b0), sinf(a0), cosf(a0) * sinf(b0) }, { cosf(a0) * cosf(b1), sinf(a0), cosf(a0) * sinf(b1) }, { cosf(a1) * cosf(b1), sinf(a1), cosf(a1) * sinf(b1) }, { cosf(a1) * cosf(b0), sinf(a1), cosf(a1) * sinf(b0) } };
      static const int o[6] = { 0, 1, 2, 0, 2, 3 }; for (int k = 0; k < 6; k++) { float *q = p[o[k]]; put(cx + q[0] * rx, cy + q[1] * ry, cz + q[2] * rz, q[0] / rx, q[1] / ry, q[2] / rz, o[k] < 2 ? c0 : c1); } } } }
static void ball(float x, float y, float z, float r, int seg, U32 c) { ell(x, y, z, r, r, r, seg, seg / 2 + 1, mulc(c, 0.82f), c, -1, 1); }
static void disc(float y, float r, int seg, U32 c, U32 e, float ny) { for (int j = 0; j < seg; j++) { float a = j * 2 * PI / seg, b = (j + 1) * 2 * PI / seg; put(0, y, 0, 0, ny, 0, c); put(cosf(a) * r, y, sinf(a) * r, 0, ny, 0, e); put(cosf(b) * r, y, sinf(b) * r, 0, ny, 0, e); } }
// tubo fra due punti con due raggi
static void tube(float x0, float y0, float z0, float x1, float y1, float z1, float r0, float r1, int seg, U32 c0, U32 c1) {
  float d[3] = { x1 - x0, y1 - y0, z1 - z0 }, l = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]); if (l < 1e-5f) return; for (int i = 0; i < 3; i++) d[i] /= l;
  float u[3], w[3]; if (fabsf(d[1]) < 0.9f) { u[0] = d[2]; u[1] = 0; u[2] = -d[0]; } else { u[0] = 0; u[1] = -d[2]; u[2] = d[1]; } l = sqrtf(u[0] * u[0] + u[1] * u[1] + u[2] * u[2]); for (int i = 0; i < 3; i++) u[i] /= l;
  w[0] = d[1] * u[2] - d[2] * u[1]; w[1] = d[2] * u[0] - d[0] * u[2]; w[2] = d[0] * u[1] - d[1] * u[0];
  for (int j = 0; j < seg; j++) { float n[2][3]; for (int k = 0; k < 2; k++) { float a = (j + k) * 2 * PI / seg; for (int i = 0; i < 3; i++) n[k][i] = u[i] * cosf(a) + w[i] * sinf(a); }
#define TB(k, e) put((e ? x1 : x0) + n[k][0] * (e ? r1 : r0), (e ? y1 : y0) + n[k][1] * (e ? r1 : r0), (e ? z1 : z0) + n[k][2] * (e ? r1 : r0), n[k][0], n[k][1], n[k][2], e ? c1 : c0)
    TB(0, 0); TB(1, 0); TB(1, 1); TB(0, 0); TB(1, 1); TB(0, 1); } }
static void bx(float x0, float y0, float z0, float x1, float y1, float z1, U32 c) { float n[6][3] = { { 0, 1, 0 }, { 0, -1, 0 }, { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
  float A[8][3]; for (int i = 0; i < 8; i++) { A[i][0] = i & 1 ? x1 : x0; A[i][1] = i & 2 ? y1 : y0; A[i][2] = i & 4 ? z1 : z0; } static const int f[6][4] = { { 2, 3, 7, 6 }, { 0, 1, 5, 4 }, { 1, 3, 7, 5 }, { 0, 2, 6, 4 }, { 4, 5, 7, 6 }, { 0, 1, 3, 2 } };
  for (int i = 0; i < 6; i++) quad(A[f[i][0]], A[f[i][1]], A[f[i][2]], A[f[i][3]], n[i], c, c, c, c); }
static void ring(float R, float r, int s, int t, U32 c, U32 c2) { for (int i = 0; i < s; i++) for (int j = 0; j < t; j++) { static const int o[6][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0 }, { 1, 1 }, { 0, 1 } }; for (int k = 0; k < 6; k++) { float a = (i + o[k][0]) * 2 * PI / s, b = (j + o[k][1]) * 2 * PI / t; put(cosf(a) * (R + r * cosf(b)), sinf(a) * (R + r * cosf(b)), r * sinf(b), cosf(a) * cosf(b), sinf(a) * cosf(b), sinf(b), (i & 1) ? c : c2); } } }
// ---------- scritte arcade 5x7 ----------
static const u8_ FO[][8] = { { 'A', 14, 17, 17, 31, 17, 17, 17 }, { 'B', 30, 17, 17, 30, 17, 17, 30 }, { 'C', 14, 17, 16, 16, 16, 17, 14 }, { 'D', 30, 17, 17, 17, 17, 17, 30 }, { 'E', 31, 16, 16, 30, 16, 16, 31 }, { 'F', 31, 16, 16, 30, 16, 16, 16 }, { 'G', 14, 17, 16, 23, 17, 17, 14 }, { 'H', 17, 17, 17, 31, 17, 17, 17 }, { 'I', 14, 4, 4, 4, 4, 4, 14 }, { 'J', 7, 2, 2, 2, 2, 18, 12 }, { 'K', 17, 18, 20, 24, 20, 18, 17 }, { 'L', 16, 16, 16, 16, 16, 16, 31 }, { 'M', 17, 27, 21, 21, 17, 17, 17 }, { 'N', 17, 25, 21, 19, 17, 17, 17 }, { 'O', 14, 17, 17, 17, 17, 17, 14 }, { 'P', 30, 17, 17, 30, 16, 16, 16 }, { 'Q', 14, 17, 17, 17, 21, 18, 13 }, { 'R', 30, 17, 17, 30, 20, 18, 17 }, { 'S', 15, 16, 16, 14, 1, 1, 30 }, { 'T', 31, 4, 4, 4, 4, 4, 4 }, { 'U', 17, 17, 17, 17, 17, 17, 14 }, { 'V', 17, 17, 17, 17, 17, 10, 4 }, { 'W', 17, 17, 17, 21, 21, 27, 17 }, { 'X', 17, 17, 10, 4, 10, 17, 17 }, { 'Y', 17, 17, 10, 4, 4, 4, 4 }, { 'Z', 31, 1, 2, 4, 8, 16, 31 },
  { '0', 14, 17, 19, 21, 25, 17, 14 }, { '1', 4, 12, 4, 4, 4, 4, 14 }, { '2', 14, 17, 1, 6, 8, 16, 31 }, { '3', 30, 1, 1, 14, 1, 1, 30 }, { '4', 2, 6, 10, 18, 31, 2, 2 }, { '5', 31, 16, 30, 1, 1, 17, 14 }, { '6', 6, 8, 16, 30, 17, 17, 14 }, { '7', 31, 1, 2, 4, 8, 8, 8 }, { '8', 14, 17, 17, 14, 17, 17, 14 }, { '9', 14, 17, 17, 15, 1, 2, 12 },
  { '.', 0, 0, 0, 0, 0, 12, 12 }, { ',', 0, 0, 0, 0, 12, 4, 8 }, { '!', 4, 4, 4, 4, 4, 0, 4 }, { '?', 14, 17, 1, 2, 4, 0, 4 }, { ':', 0, 12, 12, 0, 12, 12, 0 }, { '-', 0, 0, 0, 31, 0, 0, 0 }, { '\'', 12, 4, 8, 0, 0, 0, 0 }, { '/', 0, 1, 2, 4, 8, 16, 0 }, { '+', 0, 4, 4, 31, 4, 4, 0 }, { '<', 2, 6, 14, 30, 14, 6, 2 }, { '>', 8, 12, 14, 15, 14, 12, 8 }, { '(', 2, 4, 8, 8, 8, 4, 2 }, { ')', 8, 4, 2, 2, 2, 4, 8 }, { '*', 0, 21, 14, 31, 14, 21, 0 }, { '=', 0, 0, 31, 0, 31, 0, 0 }, { '^', 0, 4, 14, 31, 31, 0, 0 }, { '_', 0, 0, 0, 0, 0, 0, 31 } };
#define MAX2 60000
static V2 B2[MAX2]; static int n2, add2;
static void fl2(void) { if (n2) g_tris2(B2, n2, add2); n2 = 0; }
static void p2(float x, float y, U32 c) { if (n2 >= MAX2) return; V2 *v = B2 + n2++; v->x = x; v->y = y; v->r = c >> 24; v->g = c >> 16; v->b = c >> 8; v->a = c; }
static void rq(float x, float y, float w, float h, U32 a, U32 b) { if (n2 + 6 > MAX2) return; p2(x, y, a); p2(x + w, y, a); p2(x + w, y + h, b); p2(x, y, a); p2(x + w, y + h, b); p2(x, y + h, b); }
static void circ(float x, float y, float r, U32 c, U32 e, int s, float a0, float a1) { for (int i = 0; i < s; i++) { float a = a0 + (a1 - a0) * i / s, b = a0 + (a1 - a0) * (i + 1) / s; p2(x, y, c); p2(x + cosf(a) * r, y + sinf(a) * r, e); p2(x + cosf(b) * r, y + sinf(b) * r, e); } }
static int nextch(const char **s, int *acc) { int c = (u8_)*(*s)++; *acc = 0; if (c == 0xC3) { c = (u8_)*(*s)++; *acc = 1; switch (c) { case 0xA0: case 0x80: return 'A'; case 0xA8: case 0xA9: case 0x88: case 0x89: return 'E'; case 0xAC: case 0x8C: return 'I'; case 0xB2: case 0x92: return 'O'; case 0xB9: case 0x99: return 'U'; } } if (c >= 'a' && c <= 'z') c -= 32; return c; }
static int tlen(const char *s) { int n = 0, a; while (*s) { nextch(&s, &a); n++; } return n; }
static void glyph(int c, int acc, float x, float y, float p, U32 a, U32 b) { for (int i = 0; i < N(FO); i++) if (FO[i][0] == c) { for (int r = 0; r < 7; r++) { int m = FO[i][r + 1]; U32 ca = mixc(a, b, r / 7.f), cb = mixc(a, b, (r + 1) / 7.f); for (int k = 0; k < 5;) { if (!(m & (16 >> k))) { k++; continue; } int j = k; while (j < 5 && (m & (16 >> j))) j++; rq(x + k * p, y + r * p, (j - k) * p, p, ca, cb); k = j; } } if (acc) rq(x + 2 * p, y - 1.7f * p, 1.6f * p, p, a, a); return; } }
// al: 0 sinistra, 1 centro, 2 destra; con contorno e ombra
static float txt(const char *s, float x, float y, float p, U32 a, U32 b, int al) { float w = tlen(s) * 6 * p - p; if (al == 1) x -= w / 2; else if (al == 2) x -= w; U32 k = (a & 255) * 0.85f; float o = p < 2 ? p * 0.75f : p * 0.8f;
  for (int pass = 0; pass < 2; pass++) { const char *q = s; float X = x; int ac; while (*q) { int c = nextch(&q, &ac); if (!pass) { if (c != ' ') { glyph(c, ac, X + o, y + o, p, k, k); if (p >= 2.4f) { glyph(c, ac, X - o * .6f, y - o * .6f, p, k, k); glyph(c, ac, X + o, y - o * .6f, p, k, k); glyph(c, ac, X - o * .6f, y + o, p, k, k); } } } else glyph(c, ac, X, y, p, a, b); X += 6 * p; } } return w; }
static U32 hue(float h) { h = (h - floorf(h)) * 6; float r = cl(fabsf(h - 3) - 1, 0, 1), g = cl(2 - fabsf(h - 2), 0, 1), b = cl(2 - fabsf(h - 4), 0, 1); return (U32)(80 + r * 175) << 24 | (U32)(80 + g * 175) << 16 | (U32)(80 + b * 175) << 8 | 255; }
static char *num(char *o, int v, int pad) { char t[12]; int n = 0; do t[n++] = '0' + v % 10, v /= 10; while (v); while (n < pad) t[n++] = '0'; while (n) *o++ = t[--n]; *o = 0; return o; }
static char *app(char *o, const char *s) { while (*s) *o++ = *s++; *o = 0; return o; }
