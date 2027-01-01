// giocatore automatico: serve solo per le prove
extern int bot_off; static int bot(void) { if (bot_off) return 0; static u8_ D[MH][MW]; if (P1.lkf) return 0; bfs(D, P1.x, P1.z, 1); int cx = P1.x, cz = P1.z, bk = -1; if (P1.d >= 0) { nextc(P1.x, P1.z, P1.d, &cx, &cz); bk = (P1.d + 2) & 3; } int best = -1; float bs = -1e9f; static u8_ S[MH][MW], M[4][MH][MW];
  static float tick; for (int d = 0; d < 4; d++) { int nx, nz; if (!nextc(cx, cz, d, &nx, &nz) || rock[nz][nx] || (lavag[nz][nx] && lavaph(lavag[nz][nx]))) continue; bfs(S, nx, nz, 1); float s = 0; if (tsn > 1) { int m = 200; for (int i = 0; i < nmk; i++) if (MK_[i].alive && S[MK_[i].z][MK_[i].x] < m) m = S[MK_[i].z][MK_[i].x]; s = -m; } else { int m = 200, k = 200; for (int i = 0; i < 4; i++) if (sn[i].k && S[sn[i].z][sn[i].x] < k) k = S[sn[i].z][sn[i].x]; for (int i = 0; i < nmk; i++) if (MK_[i].alive) { int q = S[MK_[i].z][MK_[i].x]; if (q < m) m = q; if (q < 5) s -= (5 - q) * 6; } s -= k * 1.2f; if (m < 2) s -= 40; } if (lev == 5 && dtor[nz][nx] < 6) s -= (6 - dtor[nz][nx]) * (dtor[nz][nx] < dtor[cz][cx] ? 14 : 4); if (lev == 5) for (int i = 0; i < 3; i++) if (met[i].on == 1 && met[i].x == nx && met[i].z == nz) s -= 90; if (d == P1.d) s += .4f; if (d == bk) s -= 1.5f; if (s > bs) bs = s, best = d; }
  int j = 0; if (!powered() && P1.d >= 0) for (int i = 0; i < nmk; i++) if (MK_[i].alive) { float a = (MK_[i].px - P1.px) * DX[P1.d] + (MK_[i].pz - P1.pz) * DZ[P1.d], c = fabsf((MK_[i].px - P1.px) * DZ[P1.d]) + fabsf((MK_[i].pz - P1.pz) * DX[P1.d]); if (a > .3f && a < 1.7f && c < .4f) j = B_FIRE; } if (best < 0) return j; if (!fp) return B_UP << best | j; P1.want = best; return j; }
int bot_lev(void) { return lev; } int bot_lives(void) { return lives; } int bot_score(void) { return score; } int bot_left(void) { int n = 0; for (int i = 0; i < nmk; i++) n += MK_[i].alive; return n; }
#ifdef __wasm__
__attribute__((export_name("bot_near")))
#endif
void bot_near(int k) { evt = 9; tage[0] = 9; safe = 0; if (k) { TN.t = 0; TN.d = -1; pos(&TN); place(&P1, TN.x, TN.z, 1); chs = P1.want = 1; } else { P1.px = TN.px; fp = 1; } for (int i = 0; k && i < 2; i++) { int x = 0, z = 0; for (int d = 0; d < 4; d++) if (nextc(TN.x, TN.z, d, &x, &z)) break; place(&MK_[i], x, z, 2); MK_[i].px = TN.px; MK_[i].alive = 0; MK_[i].suck = 1.5f; MK_[i].stun = TN.px; MK_[i].v = TN.pz; landing(&MK_[i].stun, &MK_[i].v); } }
#ifndef __wasm__
#include <stdio.h>
void bot_dump(void) { printf("P %d %d d%d want%d v%.2f t%.2f tsn%.1f\n", P1.x, P1.z, P1.d, P1.want, P1.v, P1.t, tsn); for (int i = 0; i < nmk; i++) if (MK_[i].alive) printf("M%d %d,%d d%d t%.2f stop%d stun%.1f dist %d\n", i, MK_[i].x, MK_[i].z, MK_[i].d, MK_[i].t, MK_[i].stop, MK_[i].stun, dist[MK_[i].z][MK_[i].x]); for (int i = 0; i < 4; i++) printf("L%d %d,%d ", sn[i].k, sn[i].x, sn[i].z); for (int z = 0; z < H; z++) { printf("\n"); for (int x = 0; x < W; x++) putchar(G[z][x] ? 35 : lavag[z][x] ? 48 + lavag[z][x] : pit[z][x] ? 79 : 46); } printf("\n"); }
#endif

int bot_off; void bot_set(int a, int b, int c) { bot_off = 1; for (int i = 0; i < nmk; i++) MK_[i].stun = 99; } void bot_info(int *o) { o[0] = P1.x; o[1] = P1.z; o[2] = P1.d; o[3] = (int)(P1.t * 100); o[4] = P1.want; o[5] = (int)(P1.jt * 100); o[6] = P1.d >= 0 && can(&P1, 0); o[7] = P1.d >= 0 && can(&P1, 2); }
#ifdef __wasm__
__attribute__((export_name("bot_torch")))
#endif
void bot_torch(int n) { for (int i = 0; i < n && i < ntor; i++) tor[i].on = 1, tor[i].t = 1; for (int i = 0; i < nmk; i++) if (MK_[i].alive) MK_[i].stun = 9; }
// quante strade aperte ha adesso, e se e' chiuso fra i meteoriti
int bot_open(void) { int n = 0; for (int d = 0; d < 4; d++) n += can(&P1, d); return P1.d >= 0 ? 9 : n; } float bot_px(void) { return P1.px * 100 + P1.pz + P1.py; } int bot_rocks(void) { int n = 0; for (int i = 0; i < 3; i++) n += met[i].on == 2; return n; } void bot_god(void) { bot_off = 1; safe = 99; tgr = 0; for (int i = 0; i < nmk; i++) MK_[i].stun = MK_[i].stun; }
int bot_reach(void) { static u8_ D[MH][MW]; bfs(D, P1.x, P1.z, 0); int n = 0; for (int z = 0; z < H; z++) for (int x = 0; x < W; x++) n += D[z][x] != 255; return n; }
// uva attiva e una scimmietta addosso: si mangia o si attraversa?
int bot_uva(int snail, int stun, int ask) { int n = 0, m = -1; for (int i = 0; i < nmk; i++) if (MK_[i].alive) n++, m = i; if (!ask && m >= 0) { tgr = 6; safe = 0; tsn = snail ? 9 : 0; place(&MK_[m], P1.x, P1.z, 0); pos(&MK_[m]); MK_[m].stun = stun ? 1 : 0; } return n; }
#ifdef __wasm__
__attribute__((export_name("bot_show")))
#endif
void bot_show(float t) { score = 23450; showon(); stt = t; showdue = 9; for (int i = 0; i < 40; i++) fx(1 / 60.f); }
#ifdef __wasm__
__attribute__((export_name("bot_cow")))
#endif
void bot_cow(void) { for (int i = 0; i < 3; i++) if (met[i].on == 2) rock[met[i].z][met[i].x] = 0, met[i].on = 0; cowt = 0; safe = 9; }
#ifdef __wasm__
__attribute__((export_name("bot_back")))
#endif
void bot_back(void) { for (int i = 0; i < nmk; i++) if (i < 5) MK_[i].alive = 0, MK_[i].suck = MK_[i].gone = 0, MK_[i].back = i < 2 ? 1.4f : 0; tgrow = 60; tstage = 3; }
// scimmiette ferme a distanze diverse da una torcia accesa, con PaninoCarino lontano
#ifdef __wasm__
__attribute__((export_name("bot_luce")))
#endif
void bot_luce(void) { bot_off = 1; safe = 0; tor[0].on = 1; tor[0].t = 1; static u8_ D[MH][MW]; bfs(D, tor[0].x, tor[0].z, 0); int n = 0; for (int i = 0; i < nmk; i++) { float w = .8f + i * .8f, best = 9; int X = 1, Z = 1; for (int z = 1; z < H - 1; z++) for (int x = 1; x < W - 1; x++) if (open_(x, z)) { int used = 0; for (int k = 0; k < i; k++) used |= MK_[k].x == x && MK_[k].z == z; float a = x - tor[0].x, b = z - tor[0].z, q = fabsf(sqrtf(a * a + b * b) - w); if (!used && q < best) best = q, X = x, Z = z; } place(&MK_[i], X, Z, 2); MK_[i].stun = 99; n++; } }
