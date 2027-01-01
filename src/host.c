/* Simulator desktop dua layar. host quran.dat simpan keluaran < skrip */
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static FILE *D; static const char *svp; static u16 A[SW * SH], B[SW * SH]; static long nr, nb;
int plat_read(u32 o, void *p, u32 n) { nr++; nb += n; fseek(D, o, 0); return fread(p, 1, n, D); }
void plat_save(const void *p, int n) { FILE *f = fopen(svp, "wb"); fwrite(p, 1, n, f); fclose(f); } int plat_load(void *p, int n) { FILE *f = fopen(svp, "rb"); if (!f) return 0; n = fread(p, 1, n, f); fclose(f); return n; } void plat_busy(const char *s) { (void)s; }
static u32 ao[300]; static double ap; static int ak = -1, apz;
int aud_open(int s, int n) { char b[300]; if (s < 0) strcpy(b, "data/contoh.mur"); else snprintf(b, 300, "%s/%03d.mur", getenv("MUR") ? getenv("MUR") : "/tmp", s + 1); FILE *f = fopen(b, "rb"); if (!f) return 0; u32 h[2]; int ok = fread(h, 4, 2, f) == 2 && h[1] == (u32)n && fread(ao, 4, n + 2, f) == (size_t)n + 2; fclose(f); return ok; }
void aud_play(int k) { ak = k; ap = 0; } void aud_pause(int p) { apz = p; } void aud_stop(void) { ak = -1; } int aud_busy(void) { if (ak < 0) return 0; if (!apz) ap += 8000 / 60.; return ap < ao[ak + 1] - ao[ak]; } int aud_pm(void) { u32 z = ao[ak + 1] - ao[ak]; return z ? (int)(ap * 1000 / z) : 1000; }
void plat_exit(void) { puts("KELUAR"); } int plat_loader(void) { return getenv("LOADER") != 0; }
static void shot(const char *d, const char *n) { char b[300]; snprintf(b, 300, "%s/%s.ppm", d, n); FILE *f = fopen(b, "wb"); fprintf(f, "P6 256 384 255\n"); for (int s = 0; s < 2; s++) for (int i = 0; i < SW * SH; i++) { u16 v = fb[s][i]; u8 q[3] = {(v & 31) * 255 / 31, (v >> 5 & 31) * 255 / 31, (v >> 10 & 31) * 255 / 31}; fwrite(q, 1, 3, f); } fclose(f); }
static void U(u32 k) { int m = app_update(k); if (m) app_draw(m); }
extern void host_type(const char *), host_check(void); extern int host_nhit(void);
int main(int c, char **v) {
    D = fopen(v[1], "rb"); svp = v[2]; fb[0] = A; fb[1] = B; const char *e = app_init(); if (e) return puts(e), 1; char w[64]; const char *K = "udlrabxyLRes"; (void)c;
    while (scanf("%63s", w) == 1) {
        if (*w == '@') { app_draw(3); shot(v[3], w + 1); continue; } if (*w == '.') { int k = atoi(w + 1); while (k--) { app_touch(0, 0, 0); U(0); } continue; } if (*w == '=') { long r0 = nr, b0 = nb; host_type(w + 1); printf("cari %s: %d hasil, baca %ld x %ld KB\n", w + 1, host_nhit(), nr - r0, (nb - b0) / 1024); U(0); continue; } if (!strcmp(w, "CHECK")) { host_check(); continue; }
        if (*w == '+' || *w == '>') { int x, y, X, Y; if (*w == '>') sscanf(w + 1, "%d,%d,%d,%d", &x, &y, &X, &Y); else sscanf(w + 1, "%d,%d", &x, &y), X = x, Y = y; int nf = *w == '+' ? 4 : 12; for (int i = 0; i <= nf; i++) { app_touch(1, x + (X - x) * i / nf, y + (Y - y) * i / nf); U(0); } for (int i = 0; i < 40; i++) { app_touch(0, 0, 0); U(0); } continue; }
        if (!strcmp(w, "RAND")) { srand(getenv("SEED") ? atoi(getenv("SEED")) : 5); int x = 0, y = 0, on = 0; for (int i = 0; i < 300000; i++) { if (rand() % 9 == 0) { on = !on; if (on) x = rand() % SW, y = rand() % SH; } if (on && rand() % 2) x += rand() % 31 - 15, y += rand() % 41 - 20; if (x < 0) x = 0; if (y < 0) y = 0; if (x >= SW) x = SW - 1; if (y >= SH) y = SH - 1; app_touch(on, x, y); int m = app_update(rand() % 6 ? 0 : 1u << (rand() % 12)); if (m && rand() % 4 == 0) app_draw(m); } continue; }
        int m = 1; char *p = w; if (*p >= '0' && *p <= '9') m = strtol(p, &p, 10); while (m--) { app_touch(0, 0, 0); U(1u << (strchr(K, *p) - K)); app_touch(0, 0, 0); U(0); } for (int i = 0; i < 30; i++) U(0);
    }
    app_flush(); return 0;
}
