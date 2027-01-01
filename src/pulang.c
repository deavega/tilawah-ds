/* Kembali ke menu flashcart dengan menjalankan ulang berkas menunya dari kartu (YSMenu dan sejenisnya), untuk menu yang tidak menitipkan jalan pulang sendiri. */
#include <nds.h>
#include <nds/arm9/dldi.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "pulang.h"
extern const u32 pulang7[], pulang7_prm[], pulang7_end[]; void pulang9(const u32 *p) __attribute__((noreturn));
static const char *const MENU_[] = {"YSMenu.nds", "TTMenu/YSMenu.nds", "YSMenu/YSMenu.nds", "TTMenu.dat", "_DS_MENU.DAT", "R4.dat", "BOOT.NDS", "akmenu4.nds"};
static char pth[48];
static u16 crc16(const u8 *p, int n) { u16 c = 0xFFFF; while (n--) { c ^= *p++; for (int i = 0; i < 8; i++) c = c & 1 ? (c >> 1) ^ 0xA001 : c >> 1; } return c; }
/* kepala .nds yang utuh (YSMenu tidak memuat logo Nintendo, jadi cukup jumlah periksanya); berkas menu yang diacak tidak lolos */
static int sah(const u8 *h, u32 len) {
    const u32 *w = (const u32 *)h; u32 o9 = w[8], e9 = w[9], a9 = w[10], n9 = w[11], o7 = w[12], e7 = w[13], a7 = w[14], n7 = w[15];
    if (crc16(h, 0x15E) != *(const u16 *)(h + 0x15E)) return 0;
    if (!n9 || !n7 || n9 > 0x300000 || n7 > 0x40000 || o9 + n9 > len || o7 + n7 > len || (o9 | o7 | a9 | a7) & 3) return 0;
    if (a9 < 0x02000000 || a9 + n9 > 0x02380000 || e9 < a9 || e9 >= a9 + n9 || e7 < a7 || e7 >= a7 + n7) return 0;
    return (a7 >= 0x02380000 && a7 + n7 <= 0x023FE000) || (a7 >= 0x037F8000 && a7 + n7 <= 0x03810000);
}
const char *pulang_cari(const char *root) {
    if (isDSiMode()) return 0;
    for (unsigned i = 0; i < sizeof MENU_ / sizeof *MENU_; i++) {
        snprintf(pth, sizeof pth, "%s/%s", root, MENU_[i]); FILE *f = fopen(pth, "rb"); if (!f) continue; static u32 h[0x170 / 4];
        int ok = fread(h, 1, sizeof h, f) == sizeof h && !fseek(f, 0, SEEK_END) && sah((const u8 *)h, ftell(f)); fclose(f); if (ok) return pth;
    }
    return 0;
}
/* pasang pengandal kartu yang sedang dipakai ke dalam biner menu; 1 = berhasil atau tidak diperlukan */
static int dldi(u8 *b, u32 n) {
    static const char M[12] = "\xED\xA5\x8D\xBF Chishm"; u8 *s = 0; for (u32 i = 0; i + 0x80 <= n; i += 4) if (!memcmp(b + i, M, 12)) { s = b + i; break; } if (!s) return 1;
    const DLDI_INTERFACE *me = io_dldi_data; DLDI_INTERFACE *d = (DLDI_INTERFACE *)s; u32 old = (u32)me->dldiStart, sz = 1u << me->driverSize, len = (u32)me->dldiEnd - old, neu = (u32)d->dldiStart; u8 al = d->allocatedSize;
    if (d->ioInterface.features) return 1;      /* sudah membawa pengandal kartunya sendiri; YSMenu juga memeriksa namanya, jadi jangan diganti */
    if (me->driverSize > al || len > sz || s + (1u << al) > b + n) return 0;
    if (!neu) neu = (u32)d->ioInterface.startup - 0x80; memcpy(s, me, len); d->allocatedSize = al; u32 df = neu - old, end = (u32)me->dldiEnd, top = old + sz, lim = end;
    if ((u32)me->bssStart >= old && (u32)me->bssEnd > end && (u32)me->bssEnd <= top) lim = (u32)me->bssEnd;
    u32 *w = (u32 *)&d->dldiStart; for (int i = 0; i < 8; i++) w[i] += df; w = (u32 *)&d->ioInterface.startup; for (int i = 0; i < 6; i++) w[i] += df;
    struct { int f; u32 a, b, l; } R[3] = {{FIX_ALL, 0x80, len, lim}, {FIX_GLUE, (u32)me->interworkStart - old, (u32)me->interworkEnd - old, lim}, {FIX_GOT, (u32)me->gotStart - old, (u32)me->gotEnd - old, top}};
    for (int k = 0; k < 3; k++) if (me->fixSectionsFlags & R[k].f) for (u32 o = R[k].a; o < R[k].b && o + 4 <= sz; o += 4) { u32 *q = (u32 *)(s + o); if (*q >= old && *q < R[k].l) *q += df; }
    if (me->fixSectionsFlags & FIX_BSS) { u32 o = (u32)me->bssStart - old, e = (u32)me->bssEnd - old; if (o < e && e <= sz) memset(s + o, 0, e - o); }
    return 1;
}
void pulang(const char *p) {
    static u32 h[0x170 / 4], prm[7], av[7]; FILE *f = fopen(p, "rb"); if (!f) return; if (fread(h, 1, sizeof h, f) != sizeof h) { fclose(f); return; }
    u32 a9 = h[10], n9 = h[11], a7 = h[14], n7 = h[15], al = strlen(p) + 1, t9 = (n9 + 3) & ~3u; u8 *b9 = memalign(32, t9 + 64), *b7 = memalign(32, n7 + 32);
    int ok = b9 && b7 && !fseek(f, h[8], SEEK_SET) && fread(b9, 1, n9, f) == n9 && !fseek(f, h[12], SEEK_SET) && fread(b7, 1, n7, f) == n7; fclose(f);
    u32 s9 = (u32)b9, s7 = (u32)b7, m7 = a7 < 0x03000000; if (ok && (s9 < a9 || (m7 && (s9 + t9 + 64 > a7 || s7 + n7 > a7)))) ok = 0; if (ok) ok = dldi(b9, n9); if (!ok) { free(b9); free(b7); return; }
    memset(b9 + n9, 0, t9 + 64 - n9); memcpy(b9 + t9, p, al);      /* argv ditaruh tepat sesudah biner, seperti peluncur lain */
    av[0] = ARGV_MAGIC; av[1] = a9 + t9; av[2] = al; prm[0] = s9; prm[1] = a9; prm[2] = t9 + 64; prm[3] = h[9]; prm[4] = (u32)h; prm[5] = (u32)av; prm[6] = 0x02300000; u32 e7 = h[13];
    /* tabel untuk ARM9 dipindah ke ITCM lewat tumpukan DTCM: RAM utama akan ditimpa */
    u32 loc[7 + 0x170 / 4 + 7]; memcpy(loc + 7, h, sizeof h); memcpy(loc + 7 + 0x170 / 4, av, sizeof av); memcpy(loc, prm, sizeof prm); loc[4] = (u32)(loc + 7); loc[5] = (u32)(loc + 7 + 0x170 / 4);
    swiWaitForVBlank(); REG_IME = 0; irqDisable(IRQ_ALL); vramSetBankC(VRAM_C_LCD); u32 L = pulang7_end - pulang7; vu32 *v = (vu32 *)VRAM_C; for (u32 i = 0; i < L; i++) v[i] = pulang7[i];
    vu32 *q = v + (pulang7_prm - pulang7); q[0] = s7; q[1] = a7; q[2] = n7; q[3] = e7; VRAM_C_CR = VRAM_ENABLE | VRAM_C_ARM7_0x06000000;
    DC_FlushAll(); IC_InvalidateAll(); resetARM7(0x06000000); CP15_MPUDisable(); pulang9(loc);
}
