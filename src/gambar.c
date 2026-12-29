/* Perender piksel 15 bit untuk layar 256x192. Fungsi terpanas ditaruh di ITCM (memori cepat ARM9). */
#include "gfx.h"
u16 *fb[2]; static u16 *F; static int l0, l1 = SW, c0, c1 = SH;
void px_target(int s) { F = fb[s]; l0 = c0 = 0; l1 = SW; c1 = SH; }
void px_clip(int x, int y, int w, int h) { if (!w) { l0 = c0 = 0; l1 = SW; c1 = SH; return; } l0 = x < 0 ? 0 : x; c0 = y < 0 ? 0 : y; l1 = x + w > SW ? SW : x + w; c1 = y + h > SH ? SH : y + h; }
static inline u32 c15(u32 c) { return ((c >> 3) & 31) | ((c >> 6) & 0x3e0) | ((c >> 9) & 0x7c00) | 0x8000; }
#define SPREAD(c) (((c) | (c) << 16) & 0x03e07c1fu)
#define JOIN(s) (((s) | (s) >> 16) & 0x7fff)
ITCM_CODE void px_rect(int x, int y, int w, int h, u32 c) {
    if (x < l0) w -= l0 - x, x = l0; if (y < c0) h -= c0 - y, y = c0; if (x + w > l1) w = l1 - x; if (y + h > c1) h = c1 - y; if (w <= 0 || h <= 0) return;
    u32 a = c >> 24, k = c15(c); u16 *d = F + y * SW + x;
    if (a == 255) { u32 kk = k | k << 16; for (; h--; d += SW) { u16 *p = d; int n = w; if ((uintptr_t)p & 2) *p++ = k, n--; u32 *q = (u32 *)p; for (; n >= 8; n -= 8, q += 4) q[0] = q[1] = q[2] = q[3] = kk; for (; n >= 2; n -= 2) *q++ = kk; if (n) *(u16 *)q = k; } return; }
    a = (a + 4) >> 3; if (!a) return; u32 s = SPREAD(k & 0x7fff) * a; a = 32 - a;
    for (; h--; d += SW) for (int i = 0; i < w; i++) { u32 b = SPREAD(d[i] & 0x7fffu); b = ((b * a + s) >> 5) & 0x03e07c1f; d[i] = JOIN(b) | 0x8000; }
}
void px_grad(int x, int y, int w, int h, u32 t, u32 b) {
    static const u8 dz[4][4] = {{0, 4, 1, 5}, {6, 2, 7, 3}, {1, 5, 0, 4}, {7, 3, 6, 2}};      /* pola halus: 15 bit membuat gradasi berundak */
    for (int j = y < c0 ? c0 - y : 0; j < h && y + j < c1; j++) { int r = ((int)(t & 255) * (h - j) + (int)(b & 255) * j) / h, g = ((int)(t >> 8 & 255) * (h - j) + (int)(b >> 8 & 255) * j) / h, u = ((int)(t >> 16 & 255) * (h - j) + (int)(b >> 16 & 255) * j) / h;
        u16 q[4]; for (int i = 0; i < 4; i++) { int e = dz[(y + j) & 3][i]; int R = r + e, G = g + e, U = u + e; q[i] = 0x8000 | (R > 255 ? 31 : R >> 3) | (G > 255 ? 31 : G >> 3) << 5 | (U > 255 ? 31 : U >> 3) << 10; }
        for (int i = x < l0 ? l0 : x; i < x + w && i < l1; i++) F[(y + j) * SW + i] = q[i & 3]; }
}
ITCM_CODE void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    int d; if ((d = l0 - x) > 0) u += d, w -= d, x = l0; if ((d = c0 - y) > 0) v += d, h -= d, y = c0; if (x + w > l1) w = l1 - x; if (y + h > c1) h = c1 - y; if (w <= 0 || h <= 0) return;
    u32 al = c >> 24, k = c15(c), s = SPREAD(k & 0x7fff), tb[16], ia[16]; for (int i = 0; i < 16; i++) { u32 a = al == 255 ? (u32)(i * 32 + 7) / 15 : (i * al * 32 + 1912) / 3825; tb[i] = s * a; ia[i] = 32 - a; }
    int st = t->w >> 1; const u8 *sp = t->px + v * st; u16 *dp = F + y * SW + x;
    for (; h--; sp += st, dp += SW) {
        const u8 *p = sp + (u >> 1); u32 b = *p++; int odd = u & 1; if (odd) b >>= 4;
        for (int i = 0; i < w; i++) {
            u32 a = b & 15; if (a) { u32 z = ia[a]; if (!z) dp[i] = k; else { u32 q = SPREAD(dp[i] & 0x7fffu); q = ((q * z + tb[a]) >> 5) & 0x03e07c1f; dp[i] = JOIN(q) | 0x8000; } }
            if (odd) { b = i + 1 < w ? *p : 0; p++; odd = 0; } else b >>= 4, odd = 1;
        }
    }
}
