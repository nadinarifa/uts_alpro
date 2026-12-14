# Kontribusi Anggota, Riwayat Git, dan Refleksi Proyek UAS

**Mata Kuliah:** Algoritma dan Pengantar Pemrograman (SSI1144)  
**Studi Kasus 09:** Sistem Manajemen Anggaran Kegiatan Versi 2.0  
**Repository:** [https://github.com/nadinarifa/uts_alpro](https://github.com/nadinarifa/uts_alpro)

---

## 1. Pembagian Tanggung Jawab UAS

| No | Nama Mahasiswa | NIM | Branch Pengembangan | Tanggung Jawab Utama |
|:--:|---|---|:---:|---|
| 1 | **Nadin Arifa Salsabila** | 322610009 | `dev-nadin` | - Evaluasi kekurangan program UTS & analisis kebutuhan UAS.<br>- Merancang Class Diagram (`KomponenAnggaran`, `KomponenTetap`, `KomponenVariabel`, `AnggaranManager`).<br>- Mengimplementasikan parent class `KomponenAnggaran`, child class `KomponenTetap` (toleransi 5%) & `KomponenVariabel` (toleransi 10%), `hitung()`, `setRealisasi()`, `tampilBaris()`, dan `tampilDetail()` (`tahap1` s.d. `tahap5`).<br>- Dokumentasi `implementasi_oop.md`, `evaluasi_uts.md`, `perbandingan.md`. |
| 2 | **Bryant Anthony Kores Obhetan** | 322610003 | `dev-bryant` | - Mengimplementasikan class pengelola `AnggaranManager` dan array of objects (`KomponenAnggaran* daftarData[50]`).<br>- Membangun fitur `tambahData()`, `muatDataContoh()` (10 object), `tampilkanSemua()`, pencarian linear `cariData()`, perubahan & hitung ulang (`ubahData()`, `hitungUlangSemua()`), `tampilkanRekapitulasi()`, `informasiAplikasi()`, serta loop menu 1–8.<br>- Membangun fungsi bantu validasi konsol (`trimTeks`, `bacaTeks`, `bacaAngka`, `bacaPilihan`) dan `anggaran_uas.cpp`.<br>- Menjalankan 15 skenario pengujian integrasi, dokumentasi Array, Fitur, Pengujian, Refleksi/AI, GitHub Pages UAS, serta Laporan Akhir PDF. |

---

## 2. Alur Branch, Commit, dan Merge

1. **Tag Baseline UTS (`v1.0-UTS`):** Menandai versi final UTS pada commit `940fa1a` sebelum pengembangan UAS dimulai.
2. **Branch `dev-nadin` → Merge ke `main` (PR #1, commit `d250031`):**
   - Berisi 10 commit bertahap oleh Nadin (analisis kebutuhan, OOP, evaluasi & perbandingan, class diagram, serta 5 tahap implementasi parent/child class).
   - Digabungkan ke `main` melalui *Merge pull request #1*.
3. **Branch `dev-bryant` → Merge ke `main`:**
   - Berisi commit bertahap oleh Bryant yang membangun `AnggaranManager` fitur demi fitur (struktur array, `tambahData` & `muatDataContoh`, `tampilkanSemua`, `cariData`, `ubahData` & `hitungUlangSemua`, `tampilkanRekapitulasi`, menu utama 1–8), dilanjutkan dokumentasi array, fitur & tangkapan layar, 15 skenario pengujian, pembaruan GitHub Pages, dan Laporan Akhir PDF.
   - Tidak terjadi konflik merge yang merusak karena pembagian modul antara `tahap1`–`tahap5` (Nadin) dan integrasi `anggaran_uas.cpp` + dokumentasi lanjutan (Bryant) terpisah secara terstruktur; setiap perubahan pada file bersama seperti `README.md` dan `index.html` disinkronkan langsung terhadap `main` terbaru.
4. **Release Final (`v2.0-UAS`):** Tag rilis pada `main` setelah seluruh fitur, dokumentasi GitHub Pages, dan laporan akhir terintegrasi penuh.

---

## 3. Refleksi Anggota Kelompok

### Refleksi Anggota 1 — Nadin Arifa Salsabila (322610009)
- **Pembelajaran Utama:** Memindahkan logika prosedural UTS ke dalam hierarki class (`KomponenAnggaran` → `KomponenTetap` & `KomponenVariabel`) membuat aturan toleransi berbeda (5% vs 10%) dapat diterapkan lewat *virtual method* `getToleransi()` tanpa menduplikasi rumus `hitung()`.
- **Tantangan:** Menjaga kompatibilitas desain antarmuka method di `class_diagram.png` agar mudah diintegrasikan oleh anggota kedua ke dalam `AnggaranManager`.

### Refleksi Anggota 2 — Bryant Anthony Kores Obhetan (322610003)
- **Pembelajaran Utama:** Mengelola kumpulan object polimorfik di dalam array pointer `KomponenAnggaran* daftarData[50]` memperlihatkan keunggulan OOP: `AnggaranManager` cukup memanggil `daftarData[i]->hitung()` atau `tampilDetail()` tanpa perlu `if-else` manual untuk membedakan tipe Tetap dan Variabel. Selain itu, perhitungan rekapitulasi yang membaca ulang array memastikan hasil rekap selalu akurat meskipun data diubah berkali-kali.
- **Tantangan & Solusi:** Memastikan validasi input konsol bebas dari bug *buffer* `cin`/`getline` dan bug perubahan presisi `cout` saat mencetak pesan peringatan; diselesaikan dengan pembacaan berbasis `getline` + `istringstream` serta penyimpanan presisi `cout`.
