// PaninoCarino per Wii: avvio, comandi, audio, scheda SD
#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/lwp_watchdog.h>
#include <asndlib.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <math.h>
#include "../src/plat.h"
extern int gfx_torce(void); extern void gfx_video(int), gfx_init(void), gfx_end(void), gfx_usemode(int), gfx_info(char *, int); extern void *gfx_xfb(void); extern GXRModeObj *gfx_mode(void); extern int gfx_hz, gfx_modo, gfx_wide(void); extern unsigned char *core_voicebuf(void); extern void gfx_area(const int *); extern void gfx_textures(void); extern int gfx_qual, gfx_tent, gfx_vivo(void); extern int core_voice(int, int), core_voiceon(void);
static volatile int quit; static char dir[256] = "sd:/apps/PaninoCarino/";
#define VERSW "V10" // uguale a VERS in core.c
static FILE *op(const char *n, const char *m) { char b[330]; snprintf(b, 330, "%s%s", dir, n); return fopen(b, m); }
static char lb[6000]; static int ln, ldirty; static void lflush(void) { if (!ldirty) return; ldirty = 0; FILE *f = op("registro.txt", "w"); if (f) { fwrite(lb, 1, ln, f); fclose(f); } }
static void plog(const char *s) { int n = strlen(s); if (ln + n + 2 > (int)sizeof lb) return; memcpy(lb + ln, s, n); ln += n; lb[ln++] = '\n'; ldirty = 1; } // in memoria: la SD si scrive solo nel menu e all'uscita, mai mentre si gioca
static int rint_(const char *n, int d) { FILE *f = op(n, "r"); if (f) { if (fscanf(f, "%d", &d) != 1) d = -1; fclose(f); } return d; } static void wint(const char *n, int v) { FILE *f = op(n, "w"); if (f) { fprintf(f, "%d\n", v); fclose(f); } }
void p_save(const char *p, int n) { FILE *f = op("classifica.txt", "wb"); if (f) { fwrite(p, 1, n, f); fclose(f); } } int p_load(char *p, int m) { FILE *f = op("classifica.txt", "rb"); if (!f) return 0; int n = fread(p, 1, m, f); fclose(f); return n; }
void p_area(const int *a, int save) { gfx_area(a); if (save) { FILE *f = op("schermo.txt", "w"); if (f) { fprintf(f, "%d %d %d %d\n", a[0], a[1], a[2], a[3]); fclose(f); } } }
static struct { void *p; int n, hz; } sd[64]; static int ch = 1;
void a_set(int s, const short *p, int n, int hz) { u32 b = (n * 2 + 31) & ~31; void *q = memalign(32, b); memset(q, 0, b); memcpy(q, p, n * 2); DCFlushRange(q, b); if (sd[s].p) free(sd[s].p); sd[s].p = q; sd[s].n = b; sd[s].hz = hz; }
static u8 vch[64]; static float pan_; void a_pan(float p) { pan_ = p; } void p_quit(void) { quit = 1; }
void a_play(int s, float v, float r) { if (s < 0 || s >= 64 || !sd[s].p) return; for (int i = 0; i < 15; i++) { ch = ch % 15 + 1; if (ASND_StatusVoice(ch) == SND_UNUSED) break; } int k = v * 255; if (k > 255) k = 255; float p = pan_; pan_ = 0; ASND_SetVoice(ch, VOICE_MONO_16BIT, (int)(sd[s].hz * r), 0, sd[s].p, sd[s].n, (int)(k * (p > 0 ? 1 - p : 1)), (int)(k * (p < 0 ? 1 + p : 1)), NULL); vch[s] = ch; } void a_stop(int s) { if (s >= 0 && s < 64 && vch[s]) ASND_StopVoice(vch[s]); }
static int mus = -1, musv; static float musr; void a_loop(int s, float v, float r) { int k = v * 255; if (k > 255) k = 255; if (k <= 0 || !sd[s].p) { if (mus >= 0) ASND_StopVoice(0); mus = -1; return; } if (mus != s) { ASND_StopVoice(0); ASND_SetInfiniteVoice(0, VOICE_MONO_16BIT, (int)(sd[s].hz * r), 0, sd[s].p, sd[s].n, k, k); mus = s; musv = k; musr = r; return; } if (k != musv) { ASND_ChangeVolumeVoice(0, k, k); musv = k; } if (r != musr) { ASND_ChangePitchVoice(0, (int)(sd[s].hz * r)); musr = r; } }
static int rum; static void motors(int on) { for (int i = 0; i < 4; i++) { WPAD_Rumble(i, on); PAD_ControlMotor(i, on ? PAD_MOTOR_RUMBLE : PAD_MOTOR_STOP); } } void p_rumble(int ms) { rum = ms; motors(1); }
static int gcpad, wseen; int p_batt(void) { int m = -1, on = 0; for (int i = 0; i < 4; i++) { WPADData *d = WPAD_Data(i); if (d && d->err == WPAD_ERR_NONE) { on = 1; int l = WPAD_BatteryLevel(i) / 2; if (l > 100) l = 100; if (l > 0 && (m < 0 || l < m)) m = l; } } if (on) wseen = 1; else if (wseen && !gcpad) return -2; return m; }
static int vcomb; static int four(float x, float y) { if (hypotf(x, y) < .5f) return 0; return fabsf(x) > fabsf(y) ? x > 0 ? B_RIGHT : B_LEFT : y > 0 ? B_DOWN : B_UP; }
#define H(k, v) if (h & (k)) b |= v
static int readpads(void) { int b = 0; vcomb = 0; WPAD_ScanPads(); gcpad = PAD_ScanPads(); for (int i = 0; i < 4; i++) { u32 h = WPAD_ButtonsHeld(i); WPADData *d = WPAD_Data(i); if (d && d->err == WPAD_ERR_NONE) { int e = d->exp.type; if ((h & WPAD_BUTTON_1) && (h & WPAD_BUTTON_2)) vcomb = 1; H(WPAD_BUTTON_HOME, B_HOME); H(WPAD_BUTTON_PLUS, B_PAUSE);
      if (e == WPAD_EXP_NUNCHUK) { float a = d->exp.nunchuk.js.ang * (float)M_PI / 180, m = d->exp.nunchuk.js.mag; b |= four(sinf(a) * m, -cosf(a) * m); H(WPAD_BUTTON_LEFT, B_LEFT); H(WPAD_BUTTON_RIGHT, B_RIGHT); H(WPAD_BUTTON_UP, B_UP); H(WPAD_BUTTON_DOWN, B_DOWN); H(WPAD_BUTTON_A, B_FIRE); H(WPAD_NUNCHUK_BUTTON_Z, B_BOMB); H(WPAD_BUTTON_B, B_THROW); H(WPAD_NUNCHUK_BUTTON_C | WPAD_BUTTON_1, B_VIEW); }
      else if (e == WPAD_EXP_CLASSIC) { float a = d->exp.classic.ljs.ang * (float)M_PI / 180, m = d->exp.classic.ljs.mag; b |= four(sinf(a) * m, -cosf(a) * m); H(WPAD_CLASSIC_BUTTON_LEFT, B_LEFT); H(WPAD_CLASSIC_BUTTON_RIGHT, B_RIGHT); H(WPAD_CLASSIC_BUTTON_UP, B_UP); H(WPAD_CLASSIC_BUTTON_DOWN, B_DOWN); H(WPAD_CLASSIC_BUTTON_A, B_FIRE); H(WPAD_CLASSIC_BUTTON_Y, B_THROW); H(WPAD_CLASSIC_BUTTON_X, B_BOMB); H(WPAD_CLASSIC_BUTTON_B, B_VIEW); H(WPAD_CLASSIC_BUTTON_PLUS, B_PAUSE); H(WPAD_CLASSIC_BUTTON_HOME, B_HOME); }
      else { H(WPAD_BUTTON_UP, B_LEFT); H(WPAD_BUTTON_DOWN, B_RIGHT); H(WPAD_BUTTON_RIGHT, B_UP); H(WPAD_BUTTON_LEFT, B_DOWN); H(WPAD_BUTTON_2, B_FIRE); H(WPAD_BUTTON_1, B_THROW); H(WPAD_BUTTON_B, B_VIEW); H(WPAD_BUTTON_A, B_BOMB); } }
    h = PAD_ButtonsHeld(i); if ((h & PAD_TRIGGER_L) && (h & PAD_TRIGGER_R)) vcomb = 1; b |= four(PAD_StickX(i) / 72.f, -PAD_StickY(i) / 72.f); H(PAD_BUTTON_LEFT, B_LEFT); H(PAD_BUTTON_RIGHT, B_RIGHT); H(PAD_BUTTON_UP, B_UP); H(PAD_BUTTON_DOWN, B_DOWN); H(PAD_BUTTON_A, B_FIRE); H(PAD_BUTTON_Y, B_THROW); H(PAD_BUTTON_X, B_BOMB); H(PAD_BUTTON_B, B_VIEW); H(PAD_BUTTON_START, B_PAUSE); } return b; }
static void onreset(u32 a, void *b) { (void)a; (void)b; quit = 1; } static void onpower(void) { quit = 1; }
int main(int argc, char **argv) { SYS_SetResetCallback(onreset); SYS_SetPowerCallback(onpower); int sdok = fatInitDefault(); if (argc > 0 && argv && argv[0]) { char *s = strrchr(argv[0], '/'); if (s && strchr(argv[0], ':') && s - argv[0] < 240) { memcpy(dir, argv[0], s - argv[0] + 1); dir[s - argv[0] + 1] = 0; } }
  gfx_video(sdok ? rint_("video.txt", -1) : -1); GXRModeObj *rm = gfx_mode(); CON_Init(gfx_xfb(), 20, 20, rm->fbWidth, rm->xfbHeight, rm->fbWidth * VI_DISPLAY_PIX_SZ); printf("\n\n   PANINOCARINO\n   Caricamento...\n"); WPAD_Init(); PAD_Init(); WPAD_SetDataFormat(WPAD_CHAN_ALL, WPAD_FMT_BTNS); ASND_Init(); ASND_Pause(0); plog("avvio " VERSW);
  int lv = 1;
#ifdef AUTOTEST
  lv = rint_("prova.txt", 1); extern void bot_show(float); int fin = lv == 7; if (fin) lv = 6;
#endif
  gfx_init(); gfx_textures(); core_init(gfx_wide() ? 16 / 9.f : 4 / 3.f, 0, lv); { FILE *f = op("VoceLuca.pcv", "rb"); if (f) { int n = fread(core_voicebuf(), 1, 262144, f); fclose(f); plog(core_voice(n, rint_("voce.txt", 1) != 0) ? "voce caricata" : "voce non valida"); } } { int a[4]; FILE *f = op("schermo.txt", "r"); int ok = 0; if (f) { ok = fscanf(f, "%d %d %d %d", a, a + 1, a + 2, a + 3) == 4; fclose(f); } core_area(ok ? a : NULL); } char inf[300]; gfx_info(inf, 300); plog(inf); plog("motore pronto"); lflush();
  u64 t0 = gettime(); int nf = 0, von = core_voiceon(); float vt = 0, worst = 0, sum = 0; while (!quit) { int b = readpads(); u64 t = gettime(); float dt = ticks_to_microsecs(t - t0) / 1e6f; t0 = t; if (dt > .1f || !nf) dt = 1 / 60.f; int k = (int)(dt * gfx_hz + .5f); if (k < 1) k = 1; dt = k / (float)gfx_hz;
    { int q = core_state() & 255; if (q != 0 && q != 11) vcomb = 0; } if (vcomb) { vt += dt; if (vt > 1.5f) { vt = -2; gfx_usemode((gfx_modo + 1) % 3); wint("video.txt", gfx_modo); } b = 0; } else vt = 0;
#ifdef AUTOTEST
    { int q = core_state() & 255; b = (q == 0 || q == 11) && nf % 40 < 3 && nf > 200 ? 1 : 0; if (q == 11 && nf < 60) b = nf & 1 ? B_RIGHT : 0; } if (nf == 900 && !fin) b = B_VIEW; { extern void bot_torch(int); if (!fin && (lv == 3 || lv == 4) && nf == 500) bot_torch(6); } if (fin && nf == 480) bot_show(0); if (nf == 2400) quit = 1;
#endif
    u64 c0 = gettime(); core_frame(dt, b, 0, 0, 0, 0); gfx_end(); { static int ok; if (!ok && nf > 3 && nf % 20 == 4 && nf < 110) { int v = gfx_vivo(); snprintf(inf, 300, "tentativo %d: punti disegnati %d", gfx_tent, v); plog(inf); if (v > 20) ok = 1; else gfx_tent = (gfx_tent + 1) % 3; } } float ms = ticks_to_microsecs(gettime() - c0) / 1000.f; if (nf > 5) { sum += ms; if (ms > worst) worst = ms; } if (++nf == 2) { gfx_info(inf, 300); plog(inf); }
    { static const char *LN[6] = { "giungla", "ghiaccio", "lava", "tempio", "spazio", "tornado" }; static u8 noq[8]; static int pq, pl = -1, fr, lt, sl, tot, mt; static float ls, lw; int cs = core_state(), q = cs & 255, lv_ = cs >> 20 & 7, in = q == 4 || q == 5 || q == 6 || q == 12; // riflessi provati a ogni livello e tolti solo dove la Wii non ce la fa
      if (fr && (!in || lv_ != pl)) { if (fr > 60) { snprintf(inf, 300, "livello %d %s: %d disegni, media %.1f ms, massimo %.1f ms, lenti %d, torce %d, riflessi %s, pile %d", pl + 1, LN[pl], fr, ls / fr, lw, lt, mt, gfx_qual ? "si" : "no", p_batt()); plog(inf); } fr = lt = mt = 0; ls = lw = 0; }
      if (q == 3 && lv_ != pl) { gfx_qual = !noq[lv_]; sl = tot = 0; } if (in || q == 3) pl = lv_;
      if (q == 4) { int t = gfx_torce(); if (t > mt) mt = t; if (fr++ > 3) { ls += ms; if (ms > lw) lw = ms; } if (k > 1) lt++, sl++; if (++tot >= 150) { if (sl > 45 && gfx_qual) { gfx_qual = 0; noq[lv_] = 1; } sl = tot = 0; } }
      if (q != pq) { pq = q; if (q == 0 || q == 2) lflush(); } }
    int o = core_voiceon(); if (o != von) { von = o; if (o) wint("voce.txt", o - 1); } if (rum > 0) { rum -= (int)(dt * 1000); if (rum <= 0) motors(0); } VIDEO_WaitVSync(); }
  motors(0); a_loop(0, 0, 1); VIDEO_WaitVSync(); plog("uscita"); lflush(); ASND_End(); fatUnmount("sd"); exit(0); }
