# Tilawah DS

<img src="docs/ikon.png" width="96" alt="Ikon Tilawah DS">

Pembaca Al-Qur'an luring untuk **Nintendo DS, DS Lite, DSi, dan DSi XL** lewat flashcart. Mushaf di layar atas, terjemahan Kemenag di layar sentuh.

<p align="center"><img src="docs/mock.png" width="460" alt="Tilawah di Nintendo DSi XL"></p>

![Tampilan](docs/tampilan.png)

Ada masalah? Laporkan lewat [issue](https://github.com/deavega/tilawah-ds/issues) dengan menyebut konsol dan merek flashcart.

Versi lain: [PSP dan PS Vita](https://github.com/deavega/tilawah) · [Nintendo 3DS](https://github.com/deavega/tilawah-3ds) · [Nintendo Switch](https://github.com/deavega/tilawah-switch)

## Fitur

- Teks Mushaf Standar Indonesia dengan huruf LPMQ Isep Misbah, mengalir seperti mushaf
- Terjemahan Kemenag Edisi Penyempurnaan 2019, catatan kaki, dan transliterasi
- Tajwid berwarna; tiap ayat bisa dibuka hukum bacaannya beserta alasannya
- 35 materi tajwid dan tanda waqaf dengan contoh ayat; 151 contoh bisa didengar (X), langsung di kata yang dimaksud, tanpa perlu paket murotal
- Cari `yasin`, `2:255`, `baqarah 255`, `juz 30`, atau kata terjemahan
- Posisi baca tersimpan otomatis, penanda, 4 tema, 3 ukuran huruf
- Murotal Syekh Mahmud Khalil Al-Husary per ayat, dengan pengulangan untuk hafalan

## Unduh

Ambil dari halaman [Releases](https://github.com/deavega/tilawah-ds/releases/latest), tidak perlu git.

| Berkas | Isi | Ukuran |
|---|---|---|
| [Tilawah-DS.zip](https://github.com/deavega/tilawah-ds/releases/latest/download/Tilawah-DS.zip) | aplikasi | 4 MB |
| [murotal-juz30.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-juz30.zip) | suara Al-Fatihah + Juz 30 (opsional) | 42 MB |
| [murotal-30juz.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-30juz.zip) | suara lengkap 114 surah (opsional) | 1,2 GB |

## Pasang

Perlu flashcart yang mendukung homebrew (DLDI).

1. Ekstrak `Tilawah-DS.zip`, salin `Tilawah.nds` **dan** folder `Tilawah` ke akar kartu SD flashcart.
2. Untuk suara: ekstrak salah satu zip murotal, salin folder `murotal` ke dalam folder `Tilawah` tadi.
3. Buka ikon Tilawah dari menu flashcart. Folder `Tilawah` hanya untuk data, tidak perlu dibuka.

Kalau ikonnya tidak muncul di menu, pindahkan `Tilawah.nds` ke folder tempat game lain Anda berada, misalnya `Games/` di YSMenu. Folder `Tilawah` tetap di akar kartu.

```text
Kartu SD flashcart
├── Tilawah.nds                   (aplikasi)
└── Tilawah/                      (data)
    ├── BACA_DULU.txt
    ├── LISENSI-Helix.txt
    ├── save.dat                  (dibuat otomatis: posisi baca, penanda)
    └── murotal/                  (opsional)
        ├── 001.mur
        ├── ...
        └── 114.mur
```

Jangan ganti nama folder `Tilawah` atau berkas `Tilawah.nds`, dan pastikan tidak bertumpuk menjadi `murotal/murotal/001.mur`. Saat memperbarui, cukup timpa `Tilawah.nds`. Kalau dari versi 1.3 ke bawah, hapus `Tilawah.nds` lama yang ada di dalam folder; `save.dat` dan `murotal` tetap di tempatnya.

**Keluar:** tekan B di menu utama Tilawah atau sentuh **Keluar**. Anda kembali ke menu flashcart, termasuk YSMenu (`TTMenu.dat` harus tetap ada di akar kartu). Kalau menunya tidak dikenali, konsol dimatikan; di DSi biasanya ini kembali ke menu DSi.

## Tombol saat membaca

| Tombol | Fungsi |
|---|---|
| R / L | halaman mushaf berikut / sebelumnya |
| Atas / Bawah | gulir terjemahan, lalu pindah ayat |
| Kiri / Kanan | surah sebelumnya / berikutnya |
| A | menu |
| B | kembali / hentikan murotal |
| X | tajwid ayat ini |
| Y | simpan / hapus penanda |
| SELECT | putar / jeda murotal |
| START | pengaturan |
| B di menu utama | keluar |

Semua tombol di layar bawah bisa disentuh; geser untuk menggulir.

## Berkas `.mur`

Satu berkas `.mur` berisi MP3 per ayat dari EveryAyah.com untuk satu surah, ditambah daftar posisi tiap ayat. Suaranya tidak dikompresi ulang. `unduh_murotal.py` disediakan bagi yang ingin membuatnya sendiri.

## Bangun sendiri

Perlu [BlocksDS](https://github.com/blocksds/sdk).

```bash
make
```

- `src/app.c`: aplikasi; `src/main.c`: kartu, layar, dan suara; `src/gambar.c`: perender
- `src/host.c` dan `sim.sh`: simulator desktop untuk pengujian
- `tools/build.py`: membuat `data/quran.dat` dari `quran.json` milik dataset di bawah (`QURAN_JSON=/lokasi/quran.json python3 build.py`); `tools/tajwid.py`: mesin tajwid; `tools/source.py`: daftar koreksi spasi

## Kredit dan sumber data

| Bagian | Sumber |
|---|---|
| Teks Arab, terjemahan, transliterasi, catatan kaki | Kementerian Agama RI, *Al-Qur'an dan Terjemahannya*, Edisi Penyempurnaan 2019 ([quran.kemenag.go.id](https://quran.kemenag.go.id)) |
| Dataset JSON | [haidarhafiz21/alquran-terjemahan](https://github.com/haidarhafiz21/alquran-terjemahan) |
| Murotal | Syekh Mahmud Khalil Al-Husary, rekaman per ayat dari [EveryAyah.com](https://everyayah.com) |
| Huruf Arab | LPMQ Isep Misbah, © Lajnah Pentashihan Mushaf Al-Qur'an, Kementerian Agama RI |
| Huruf Latin | [Inter](https://github.com/rsms/inter) oleh Rasmus Andersson (SIL OFL 1.1) |
| Data pembanding tajwid | [cpfair/quran-tajweed](https://github.com/cpfair/quran-tajweed) (CC BY 4.0) |
| Waktu tiap kata untuk suara contoh tajwid | [cpfair/quran-align](https://github.com/cpfair/quran-align) (CC BY 4.0); potongan suara dari murotal Al-Husary, everyayah.com |
| Dekoder MP3 | Helix MP3 Decoder, RealNetworks ([RPSL](src/helix/RPSL.txt)), lewat [ultraembedded/libhelix-mp3](https://github.com/ultraembedded/libhelix-mp3) |
| SDK | [BlocksDS](https://github.com/blocksds/sdk) dan libnds |

Hak atas teks, terjemahan, huruf, dan rekaman tetap pada pemiliknya masing-masing. Bila Anda pemilik hak dan berkeberatan, silakan buka [issue](https://github.com/deavega/tilawah-ds/issues).

## Catatan

- Aplikasi ini **bukan produk resmi** Kementerian Agama dan **belum ditashih** LPMQ.
- Sebagian spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat; daftarnya ada di `tools/source.py`.
- Tajwid dihitung otomatis dan materinya ditulis sebagai ringkasan. Untuk belajar tajwid, talaqqi dengan guru tetap yang utama.
