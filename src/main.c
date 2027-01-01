/* Platform Nintendo DS (BlocksDS): dua layar 15 bit, kartu lewat DLDI, murotal MP3 titik tetap (Helix). */
#include "gfx.h"
#include <fat.h>
#include <filesystem.h>
#include <dirent.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "helix/mp3dec.h"
#include "pulang.h"
static u16 fa[SW * SH] ALIGN(32), fbb[SW * SH] ALIGN(32); static u16 *vt, *vb; static char root[8] = "fat:"; static int df = -1;
static void aud_pump(int max);

/* ================= berkas ================= */
int plat_read(u32 off, void *p, u32 n) { if (lseek(df, off, SEEK_SET) != (off_t)off) return 0; u32 r = 0; while (r < n) { int k = read(df, (char *)p + r, n - r > 65536 ? 65536 : n - r); if (k <= 0) break; r += k; } return r; }
static char *path(const char *n) { static char b[64]; snprintf(b, sizeof b, "%s/Tilawah/%s", root, n); return b; }
void plat_save(const void *p, int n) {
    char t[64], d[64]; strcpy(t, path("save.tmp")); strcpy(d, path("save.dat")); int f = open(t, O_WRONLY | O_CREAT | O_TRUNC, 0666); if (f < 0) return;
    int ok = write(f, p, n) == n; if (close(f)) ok = 0; if (ok) { unlink(d); rename(t, d); }
}
static int rd(const char *a, void *p, int n) { int f = open(a, O_RDONLY); if (f < 0) return 0; int r = read(f, p, n); close(f); return r; }
int plat_load(void *p, int n) { int r = rd(path("save.dat"), p, n); return r == n ? r : rd(path("save.tmp"), p, n); }

/* ================= layar ================= */
static void blit(int m) { if (m & 1) { DC_FlushRange(fa, sizeof fa); dmaCopyHalfWords(3, fa, vt, sizeof fa); } if (m & 2) { DC_FlushRange(fbb, sizeof fbb); dmaCopyHalfWords(3, fbb, vb, sizeof fbb); } }
void plat_busy(const char *s) { (void)s; swiWaitForVBlank(); blit(2); }

/* ================= murotal =================
 * Cincin PCM mono diputar berulang oleh perangkat keras; pewaktu 0+1 menghitung sampel yang sudah keluar. */
#define RN 32768
#define LEAD 2048
static s16 ring[RN] ALIGN(32), pcm[1152 * 2]; static u8 ibuf[4096 + 8]; static HMP3Decoder dec;
static int ch = -1, hz = 22050, af = -1, asur, playing, paused, more, inpos, infill; static u32 aoff[290], a0, a1, ap_, wr, rp_, endp, startp, dsmp; static u16 tm0;
static u32 rpos(void) { if (ch >= 0) { u16 t = TIMER1_DATA; rp_ += (u16)(t - tm0); tm0 = t; } return rp_; }
static void hw_stop(void) { if (ch >= 0) { rpos(); soundKill(ch); ch = -1; } TIMER0_CR = TIMER1_CR = 0; }
static void put(const s16 *s, int n) { while (n) { u32 i = wr & (RN - 1); int k = RN - i; if (k > n) k = n; if (s) memcpy(ring + i, s, k * 2), s += k; else memset(ring + i, 0, k * 2); u32 a = (u32)(ring + i) & ~31u; DC_FlushRange((void *)a, ((k * 2 + 63) & ~31)); wr += k; n -= k; } }
static void rev(int a, int b) { for (b--; a < b; a++, b--) { s16 t = ring[a]; ring[a] = ring[b]; ring[b] = t; } }
static void hw_start(void) {                           /* putar cincin sehingga sampel berikutnya ada di awal */
    u32 r = rp_ & (RN - 1), sh = rp_ - 0; if (r) { rev(0, r); rev(r, RN); rev(0, RN); } wr -= sh; endp = endp > sh ? endp - sh : 0; startp -= sh; rp_ = 0; DC_FlushRange(ring, sizeof ring);
    u16 per = TIMER_FREQ_SHIFT(hz, 1, 1); TIMER0_CR = TIMER1_CR = 0; TIMER0_DATA = per * 2; TIMER1_DATA = 0; tm0 = 0; TIMER1_CR = TIMER_ENABLE | TIMER_CASCADE;
    ch = soundPlaySample(ring, SoundFormat_16Bit, sizeof ring, hz, 127, 64, true, 0); TIMER0_CR = TIMER_ENABLE | ClockDivider_1;
}
int aud_open(int s, int n) {
    if (af >= 0 && asur == s) return 1; if (af >= 0) close(af); af = -1; char b[24]; snprintf(b, sizeof b, "murotal/%03d.mur", s + 1); int f = open(s < 0 ? "nitro:/contoh.mur" : path(b), O_RDONLY);      /* -1: suara contoh tajwid, ikut di dalam aplikasi */ if (f < 0) return 0;
    u32 h[2]; int z = (n + 2) * 4; if (read(f, h, 8) != 8 || memcmp(h, "MUR1", 4) || h[1] != (u32)n || read(f, aoff, z) != z || lseek(f, 0, SEEK_END) != (off_t)aoff[n + 1]) { close(f); return 0; } af = f; asur = s; return 1;
}
void aud_play(int k) {
    a0 = ap_ = aoff[k]; a1 = aoff[k + 1]; inpos = infill = 0; if (!dec) dec = MP3InitDecoder(); else { MP3FreeDecoder(dec); dec = MP3InitDecoder(); } playing = more = dec != 0; paused = 0; dsmp = 0;
    if (af < 0 || lseek(af, a0, SEEK_SET) != (off_t)a0) more = 0;
    if (ch < 0) { rp_ = wr = 0; memset(ring, 0, sizeof ring); } else wr = rpos() + LEAD; startp = endp = wr; aud_pump(6); if (ch < 0) hw_start();
}
void aud_pause(int p) { if (p == paused || !playing) return; paused = p; if (p) hw_stop(); else { put(0, 256); hw_start(); } }
void aud_stop(void) { hw_stop(); playing = more = 0; if (af >= 0) close(af); af = -1; }
static void aud_pump(int max) {
    if (!playing || paused) return; u32 r = rpos(); if ((s32)(wr - r) < 64 && ch >= 0) { u32 d = r + LEAD - wr; wr += d; if (more) endp += d; }      /* tertinggal: lanjutkan dari depan */
    while (max-- && (int)(wr - r) < RN - 2304) {
        if (!more) { put(0, 576); continue; }
        if (infill - inpos < 1500 && ap_ < a1) { memmove(ibuf, ibuf + inpos, infill - inpos); infill -= inpos; inpos = 0; int n = 4096 - infill; if ((u32)n > a1 - ap_) n = a1 - ap_; n = read(af, ibuf + infill, n); if (n <= 0) { ap_ = a1; n = 0; } infill += n; ap_ += n; }
        int o = MP3FindSyncWord(ibuf + inpos, infill - inpos); if (o < 0) { more = 0; endp = wr; continue; } inpos += o; u8 *q = ibuf + inpos; int left = infill - inpos, e = MP3Decode(dec, &q, &left, pcm, 0);
        if (e == ERR_MP3_INDATA_UNDERFLOW) { more = 0; endp = wr; continue; } if (e && e != ERR_MP3_MAINDATA_UNDERFLOW) { inpos++; continue; } inpos = q - ibuf;
        MP3FrameInfo in; MP3GetLastFrameInfo(dec, &in); int n = e ? 0 : in.outputSamps; if (!n) continue; if (in.nChans == 2) { n >>= 1; for (int i = 0; i < n; i++) pcm[i] = (pcm[2 * i] + pcm[2 * i + 1]) >> 1; }
        if (in.samprate != hz) { if (ch >= 0) { hw_stop(); hz = in.samprate; rp_ = wr = startp = endp = 0; memset(ring, 0, sizeof ring); put(pcm, n); dsmp += n; endp = wr; hw_start(); r = 0; continue; } hz = in.samprate; }
        put(pcm, n); dsmp += n; endp = wr;
    }
}
int aud_busy(void) { return playing && (more || (s32)(endp - rpos()) > 0); }
int aud_pm(void) { u32 used = ap_ - a0 - (infill - inpos); s32 pl = rpos() - startp; if (!used || pl <= 0 || !dsmp) return 0; u32 tot = (u32)((u64)dsmp * (a1 - a0) / used); return tot ? (int)((u64)pl * 1000 / tot) : 0; }

/* ================= utama ================= */
int plat_loader(void) { static int r = -1; if (r < 0) r = __system_bootstub->bootsig == BOOTSIG || pulang_cari(root); return r; }      /* peluncur menitipkan jalan pulang di ujung RAM */
void plat_exit(void) { aud_stop(); soundDisable(); swiWaitForVBlank(); if (__system_bootstub->bootsig != BOOTSIG) { const char *p = pulang_cari(root); if (p) pulang(p); } exit(0); }      /* tanpa jalan pulang, libnds mematikan konsol */
static void fatal(const char *a, const char *b) { consoleDemoInit(); printf("\n Tilawah\n\n %s\n\n %s\n\n START: keluar\n", a, b); while (1) { swiWaitForVBlank(); scanKeys(); if (keysDown() & KEY_START) exit(0); } }
static int data(const char *p);
/* Peluncur tanpa argv tidak memberi tahu letak aplikasi: cari Tilawah.nds di folder mana pun, paling dalam tiga tingkat. */
static int cari(const char *d, int lv) {
    DIR *q = opendir(d); if (!q) return 0; struct dirent *e; int ok = 0;
    while (!ok && (e = readdir(q))) {
        const char *n = e->d_name; if (n[0] == '.' || strlen(d) + strlen(n) > 230) continue; char b[256]; snprintf(b, sizeof b, "%s%s%s", d, d[strlen(d) - 1] == '/' ? "" : "/", n);
        if (e->d_type == DT_DIR) { if (lv < 3 && strcasecmp(n, "murotal")) ok = cari(b, lv + 1); }
        else if (!strncasecmp(n, "tilawah", 7) && strlen(n) > 4 && !strcasecmp(n + strlen(n) - 4, ".nds")) ok = nitroFSInit(b) && data("nitro:/quran.dat");
    }
    closedir(q); return ok;
}
static int data(const char *p) { df = open(p, O_RDONLY); return df >= 0; }
#ifdef BENCH
extern void bench(void); volatile u32 bm[16]; extern char end[];
u32 free_kb(void) { u32 n = 0; void *q[64]; int c = 0; for (u32 z = 1 << 21; z >= 4096; z >>= 1) while (c < 64 && (q[c] = malloc(z))) n += z, c++; while (c) free(q[--c]); return n / 1024; }
u32 dec_ms(void) { if (!aud_open(1, 286)) return 0; aud_play(283); cpuStartTiming(2); for (int i = 0; i < 40; i++) { rp_ = wr; int c = ch; ch = -1; aud_pump(1); ch = c; } u32 t = (u64)cpuEndTiming() * 1000 / 33513982; aud_stop(); return t; }      /* 40 bingkai = 1045 ms suara */
#endif
int main(int argc, char **argv) {
    if (isDSiMode()) setCpuClock(true); lcdMainOnTop(); soundEnable();
    videoSetMode(MODE_5_2D); videoSetModeSub(MODE_5_2D); vramSetBankA(VRAM_A_MAIN_BG); vramSetBankC(VRAM_C_SUB_BG); vt = bgGetGfxPtr(bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0)); vb = bgGetGfxPtr(bgInitSub(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0));
    fb[0] = fa; fb[1] = fbb; for (int s = 0; s < 2; s++) { px_target(s); px_grad(0, 0, SW, SH, s ? HEX(0x0A443C) : HEX(0x12705C), HEX(0x0A443C)); } blit(3);
    if (!fatInitDefault()) fatal("Kartu tidak terbaca.", "Pastikan flashcart mendukung DLDI.");
    char *cw = getcwd(0, 0); if (cw) { char *c = strchr(cw, ':'); if (c && c - cw < 6) { c[1] = 0; strcpy(root, cw); } free(cw); } { char b[24]; snprintf(b, sizeof b, "%s/Tilawah", root); mkdir(b, 0777); }
    if (!data(path("quran.dat"))) { char b[40]; int ok = argc > 0 && argv && argv[0] && strstr(argv[0], ".nds") && nitroFSInit(argv[0]) && data("nitro:/quran.dat"); static const char *q[2] = {"Tilawah/Tilawah.nds", "Tilawah.nds"}; for (int i = 0; i < 2 && !ok; i++) { snprintf(b, sizeof b, "%s/%s", root, q[i]); ok = nitroFSInit(b) && data("nitro:/quran.dat"); } if (!ok) { char d[10]; snprintf(d, sizeof d, "%s/", root); ok = cari(d, 1); } if (!ok) ok = nitroFSInit(NULL) && data("nitro:/quran.dat");      /* argv dari peluncur; sebagian flashcart lama tidak mengirimnya */
        if (!ok) fatal("Data tidak ditemukan.", "Beri nama: Tilawah.nds"); }
    const char *e = app_init(); if (e) fatal("Gagal memuat.", e);
    int m = app_update(0); app_draw(m | 3); m = 3;
#ifdef BENCH
    bench();
#endif
    static const u16 K[12] = {KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_A, KEY_B, KEY_X, KEY_Y, KEY_L, KEY_R, KEY_START, KEY_SELECT}; int tx = 0, ty = 0;
    while (1) {
        swiWaitForVBlank(); if (m) blit(m); aud_pump(3);
        scanKeys(); u32 h = keysHeld(), k = 0; for (int i = 0; i < 12; i++) if (h & K[i]) k |= 1u << i; int on = 0; if (h & KEY_TOUCH) { touchPosition t; touchRead(&t); if (t.px || t.py) { tx = t.px; ty = t.py; on = 1; } } app_touch(on, tx, ty);
        m = app_update(k); aud_pump(3); if (m) app_draw(m);
    }
}
