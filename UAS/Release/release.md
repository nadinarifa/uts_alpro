# Release & Petunjuk Menjalankan Program (UAS v2.0)

## 1. Informasi Release

| Versi | Tag Git | Deskripsi | Tautan |
|---|---|---|---|
| **Versi UTS** | `v1.0-UTS` | Versi final proyek UTS prosedural (Modul A, Modul B, dan Integrasi) | [Release v1.0-UTS](https://github.com/nadinarifa/uts_alpro/releases/tag/v1.0-UTS) |
| **Versi UAS** | `v2.0-UAS` | Versi final proyek UAS berbasis Array of Objects & OOP (`AnggaranManager` + hierarki `KomponenAnggaran`) | [Release v2.0-UAS](https://github.com/nadinarifa/uts_alpro/releases/tag/v2.0-UAS) |
| **Repository** | `main` | Kode sumber lengkap UTS & UAS | [nadinarifa/uts_alpro](https://github.com/nadinarifa/uts_alpro) |
| **GitHub Pages** | `gh-pages` / `main` | Dokumentasi Web Terintegrasi UAS v2.0 (`index.html`) & Arsip UTS (`uts.html`) | [GitHub Pages Kelompok 09](https://nadinarifa.github.io/uts_alpro/) |
| **Laporan Akhir** | PDF | Laporan Akhir UAS Studi Kasus 09 (10–15 halaman) | [Laporan_Akhir_Kelompok_09_UAS.pdf](../Laporan/Laporan_Akhir_Kelompok_09_UAS.pdf) |

---

## 2. Petunjuk Kompilasi dan Menjalankan Program UAS (`v2.0-UAS`)

Pastikan kompiler C++ (`g++` / MinGW-W64 / GCC / Clang) sudah terpasang di sistem Anda.

### Langkah Menjalankan Aplikasi Utama UAS:
```bash
cd UAS/Source-Code
g++ -Wall -Wextra -std=c++17 anggaran_uas.cpp -o anggaran_uas
./anggaran_uas
```
*(Di Windows PowerShell / CMD, jalankan `.\anggaran_uas.exe`)*

### Panduan Singkat Penggunaan Menu:
1. Saat program dimulai, pilih `y` untuk memuat **10 data contoh komponen** (`T01`–`T05` Tetap, `V01`–`V05` Variabel) atau `t` untuk memulai dengan **array kosong** (`0/50`).
2. Gunakan angka `1`–`8` pada menu utama:
   - `1`: Tambahkan Komponen baru (kode unik, jenis Tetap/Variabel, rencana > 0, realisasi >= 0).
   - `2`: Tampilkan Seluruh Komponen dalam tabel terstruktur.
   - `3`: Cari Komponen berdasarkan kode (Linear Search).
   - `4`: Ubah Realisasi komponen dan hitung ulang otomatis.
   - `5`: Hitung Ulang Seluruh Komponen.
   - `6`: Tampilkan Rekapitulasi (total, rata-rata, ekstrem, penyimpangan terbesar, dan kondisi akhir).
   - `7`: Informasi Aplikasi.
   - `8`: Keluar dari aplikasi.
