// quello che il gioco chiede alla macchina (web o Wii)
#pragma once
typedef unsigned char u8_; typedef unsigned int U32; typedef float M34[3][4];
typedef struct { float x, y, z; signed char nx, ny, nz, mat; u8_ r, g, b, a; } V;   // 20 byte
typedef struct { float x, y; u8_ r, g, b, a; } V2;                                    // 12 byte
enum { F_EMI = 1, F_BLEND = 2, F_ADD = 4, F_NOZW = 8, F_NOZ = 16 };
// grafica
void g_mesh(int slot, const V *v, int nlit, int n);   // prima i triangoli illuminati, poi quelli che brillano
void g_begin(void);
void g_cam(float sx, float sy, float n, float f, const float *view);                  // prospettiva + vista 3x4
void g_env(float lx, float ly, float lz, float r, float amb, U32 fog, float fogd, float time, int world);
void g_lights(const float *xyzr, int n);                                              // torce accese
void g_draw(int slot, int first, int n, const float *m, U32 tint, int flags);
void g_2d(float w, float h);
void g_tris2(const V2 *v, int n, int add);
// suono e memoria
void a_set(int slot, const short *p, int n, int hz);
void a_play(int slot, float vol, float pitch);
void a_pan(float p);                                                                  // -1 sinistra, 1 destra: vale per il prossimo suono
void a_stop(int slot);
void a_loop(int slot, float vol, float rate);                                         // musica che gira: chiamata di continuo, volume 0 = ferma
void p_save(const char *p, int n); int p_load(char *p, int max);
void p_rumble(int ms); void p_quit(void); int p_batt(void);   // pile del telecomando: percento, -1 non si sa, -2 staccato
void p_area(const int *a, int save);   // solo Wii: margini dell'immagine (sinistra, alto, destra, basso)
void core_area(const int *a);          // solo Wii: margini salvati, NULL = prima volta
// il gioco
enum { B_FIRE = 1, B_VIEW = 2, B_PAUSE = 4, B_THROW = 8, B_UP = 16, B_RIGHT = 32, B_DOWN = 64, B_LEFT = 128, B_HOLD = 256, B_HOME = 512, B_BOMB = 1024 }; // B_HOLD: comando con un tasto solo, tenuto premuto cambia visuale
void core_init(float aspect, int touch, int startlevel);
void core_aspect(float a); void core_touch(int on);
void core_frame(float dt, int buttons, float tapx, float tapy, int tap, int ch);      // tap in 0..1
int core_state(void);
