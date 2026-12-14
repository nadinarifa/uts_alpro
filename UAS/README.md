# UAS Algoritma dan Pengantar Pemrograman (SSI1144)

**Studi Kasus 09: Sistem Manajemen Anggaran Kegiatan Versi 2.0**  
Pengembangan dari proyek UTS *"Sistem Pemeriksaan Anggaran Kegiatan Mahasiswa"* menuju aplikasi berbasis **Array of Objects** dan **Object-Oriented Programming (OOP)**.

---

## Anggota Kelompok 09

| No | Nama Mahasiswa | NIM | Tanggung Jawab Utama UAS |
|:--:|---|---|---|
| 1 | **Nadin Arifa Salsabila** | 322610009 | Parent & Child Class (`KomponenAnggaran`, `KomponenTetap`, `KomponenVariabel`), perhitungan, validasi, Class Diagram, analisis kebutuhan, implementasi OOP, evaluasi UTS |
| 2 | **Bryant Anthony Kores Obhetan** | 322610003 | Class pengelola `AnggaranManager`, Array of Objects (`daftarData[50]`), menu 1–8, pencarian linear, ubah data & hitung ulang, rekapitulasi, pengujian 15 skenario, dokumentasi array/fitur/AI/kontribusi, GitHub Pages UAS, Laporan Akhir |

---

## Struktur Folder UAS

- [`UAS/Source-Code/anggaran_uas.cpp`](Source-Code/anggaran_uas.cpp) — Source code final terintegrasi Versi 2.0
- [`UAS/Source-Code/tahap1_parent_class.cpp`](Source-Code/tahap1_parent_class.cpp) s.d. [`tahap5_tampil_dan_main_uji.cpp`](Source-Code/tahap5_tampil_dan_main_uji.cpp) — Tahapan pengembangan class oleh Anggota 1
- [`UAS/Analisis_kebutuhan/analisis_kebutuhan.md`](Analisis_kebutuhan/analisis_kebutuhan.md) — Analisis kebutuhan UAS & struktur menu
- [`UAS/Class_diagram/class_diagram.md`](Class_diagram/class_diagram.md) — Class diagram & penjelasannya
- [`UAS/Implementasi_Array/implementasi_array.md`](Implementasi_Array/implementasi_array.md) — Penjelasan struktur & operasi array of objects
- [`UAS/Implementasi_OOP/implementasi_oop.md`](Implementasi_OOP/implementasi_oop.md) — Penjelasan parent, child, constructor, encapsulation, inheritance
- [`UAS/Fitur_Aplikasi/fitur_aplikasi.md`](Fitur_Aplikasi/fitur_aplikasi.md) — Penjelasan & tangkapan layar ke-8 menu
- [`UAS/Perbandingan_UTS_&_UAS/evaluasi_uts.md`](Perbandingan_UTS_&_UAS/evaluasi_uts.md) & [`perbandingan.md`](Perbandingan_UTS_&_UAS/perbandingan.md) — Evaluasi kekurangan UTS & perbandingan UTS–UAS
- [`UAS/Pengujian/pengujian_uas.md`](Pengujian/pengujian_uas.md) — 15 skenario pengujian integrasi & log perbaikan
- [`UAS/Kontribusi/kontribusi.md`](Kontribusi/kontribusi.md) — Kontribusi, riwayat Git, & refleksi anggota
- [`UAS/Penggunaan_AI/penggunaan_ai.md`](Penggunaan_AI/penggunaan_ai.md) — Transparansi penggunaan AI
- [`UAS/Release/release.md`](Release/release.md) — Tautan release & petunjuk menjalankan program
- [`UAS/Laporan/Laporan_Akhir_Kelompok_09_UAS.pdf`](Laporan/Laporan_Akhir_Kelompok_09_UAS.pdf) — Laporan akhir PDF (10–15 halaman)

---

## Cara Menjalankan Program UAS

```bash
cd UAS/Source-Code
g++ -Wall -Wextra -std=c++17 anggaran_uas.cpp -o anggaran_uas
./anggaran_uas
```
