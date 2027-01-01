#pragma once
#include <stdint.h>
#ifndef HOST
#include <nds.h>
#else
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef int8_t s8; typedef int16_t s16;
#define ITCM_CODE
#endif
#define SW 256
#define SH 192
/* warna: 0xAABBGGRR, sama dengan versi PSP; diubah ke 15 bit saat digambar */
#define HEX(h) (0xff000000u | (((h) & 0xff) << 16) | ((h) & 0xff00) | (((h) >> 16) & 0xff))
#define ALPHA(c, a) (((c) & 0xffffffu) | ((u32)(a) << 24))
typedef struct { const u8 *px; u16 w, h; } Tex;            /* A4 lurus, nibel bawah = piksel kiri */
/* gambar.c: perender piksel, dipakai bersama simulator */
extern u16 *fb[2];                                         /* 0 = layar atas, 1 = layar bawah (sentuh) */
void px_target(int s);
void px_rect(int x, int y, int w, int h, u32 c);
void px_grad(int x, int y, int w, int h, u32 top, u32 bot);
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c);
void px_clip(int x, int y, int w, int h);                  /* w = 0: seluruh layar */
enum { K_UP = 1, K_DOWN = 2, K_LEFT = 4, K_RIGHT = 8, K_A = 16, K_B = 32, K_X = 64, K_Y = 128, K_L = 256, K_R = 512, K_START = 1024, K_SELECT = 2048 };
/* platform */
int plat_read(u32 off, void *p, u32 n);                    /* baca quran.dat; jumlah byte terbaca */
void plat_save(const void *p, int n);
int plat_load(void *p, int n);
void plat_exit(void);                                      /* kembali ke menu peluncur, atau matikan konsol */
int plat_loader(void);                                     /* 1 = peluncur bisa menerima kembali */
void plat_busy(const char *s);                             /* sedang memuat: tampilkan layar bawah yang baru digambar */
int aud_open(int surah, int n);
void aud_play(int k);
void aud_pause(int p);
void aud_stop(void);
int aud_busy(void);
int aud_pm(void);
/* aplikasi */
const char *app_init(void);                                /* 0 bila berhasil, atau pesan kesalahan */
void app_touch(int on, int x, int y);
int app_update(u32 held);                                  /* 60x/detik; bit 0 = layar atas berubah, bit 1 = bawah */
void app_draw(int which);
void app_flush(void);
