# Pernyataan dan Dokumentasi Penggunaan AI (Proyek UAS)

**Mata Kuliah:** Algoritma dan Pengantar Pemrograman (SSI1144)  
**Kelompok 09:**
1. Nadin Arifa Salsabila (NIM: 322610009)
2. Bryant Anthony Kores Obhetan (NIM: 322610003)

Sesuai **Kebijakan Penggunaan AI (Bagian T Panduan UAS)**, berikut dokumentasi transparan penggunaan alat bantu AI selama pengembangan Sistem Manajemen Anggaran Kegiatan Versi 2.0.

---

## 1. Nama Alat dan Tujuan
- **Nama Alat:** Google Gemini / Antigravity AI Assistant
- **Tujuan Penggunaan:**
  1. Memvalidasi rancangan implementasi `AnggaranManager` agar konsisten dengan Class Diagram dan method pada parent/child class (`KomponenAnggaran`, `KomponenTetap`, `KomponenVariabel`).
  2. Mempelajari pola aman validasi input konsol C++ menggunakan `getline` + `istringstream` dan pengelolaan memori array pointer (`new` / `delete` di destructor).
  3. Membantu menyusun kerangka dokumentasi pengujian 15 skenario, halaman GitHub Pages terintegrasi, dan format laporan akhir.

---

## 2. Prompt Utama yang Digunakan
1. *"Bagaimana cara mengelola array statis berisi pointer parent class `KomponenAnggaran* daftarData[50]` agar bisa menyimpan `KomponenTetap` dan `KomponenVariabel` sekaligus mencegah memory leak saat program ditutup?"*
2. *"Mengapa pencampuran `cin >>` dan `getline()` sering membuat input teks terlewati, dan bagaimana cara aman membaca angka dengan `istringstream` agar input seperti `100abc` ikut ditolak?"*
3. *"Bantu cek kesesuaian method `AnggaranManager` pada `anggaran_uas.cpp` dengan Class Diagram dan 15 skenario uji minimum UAS."*

---

## 3. Jawaban AI yang Diadopsi
- Pola array pointer `KomponenAnggaran* daftarData[KAPASITAS_MAKS]` dengan inisialisasi `nullptr` di constructor dan pembebasan memori di `~AnggaranManager()`.
- Pola fungsi bantu `trimTeks()`, `bacaTeks()`, `bacaAngka()`, dan `bacaPilihan()` berbasis `getline` + `istringstream` dengan pengecekan sisa karakter `(iss >> sisa)`.
- Struktur skrip uji otomatis untuk memverifikasi ke-15 skenario uji pada executable `anggaran_uas.exe`.

---

## 4. Perubahan dan Pemeriksaan oleh Mahasiswa
Mahasiswa memeriksa, mengedit, dan menyesuaikan seluruh bagian kode agar sesuai studi kasus 09:
- Memastikan nilai konstanta toleransi (`TOLERANSI_TETAP = 5.0`, `TOLERANSI_VARIABEL = 10.0`) dan rumus perkalian silang pada `hitung()` tetap konsisten dengan aturan proyek UTS/UAS.
- Menemukan dan memperbaiki bug saat menguji kode: pemanggilan `setprecision(0)` di `bacaAngka()` sempat mengubah presisi global `cout`, sehingga mahasiswa menambahkan `streamsize precLama = cout.precision()` untuk memulihkannya.
- Menambahkan prompt awal opsional (`Muat 10 data contoh? y/t`) agar baik demonstrasi 10 object maupun pengujian array kosong dapat dilakukan langsung melalui aplikasi tanpa mengubah kode.

---

## 5. Hasil Pengujian
Seluruh kode dikompilasi menggunakan `g++ -Wall -Wextra -std=c++17` tanpa *error* maupun *warning*, dan seluruh **15 skenario uji wajib** (data normal, kode duplikat, kapasitas penuh 50/50, array kosong, tampil semua, pencarian linear ada/tidak ada, ubah realisasi & hitung ulang, input negatif, menu tidak valid, perhitungan `KomponenTetap` vs `KomponenVariabel`, rekapitulasi, dan keluar) dinyatakan **Berhasil**.

---

## 6. Refleksi Manfaat dan Kelemahan AI
- **Manfaat:** Mempercepat penelusuran *edge case* (seperti `12abc` pada input numerik dan manajemen destructor array pointer) serta membantu menjaga konsistensi dokumentasi dengan kode.
- **Kelemahan:** Saran kode awal terkadang memperkenalkan fitur di luar konteks desain kelompok (seperti penggunaan `std::vector`) atau memicu efek samping kecil pada *state* global `cout` sehingga tetap wajib diperiksa, dikompilasi, dan diuji langsung oleh mahasiswa.
- **Akuntabilitas:** Seluruh anggota kelompok memahami setiap baris kode dan siap menjelaskan maupun memodifikasi program secara langsung pada sesi verifikasi individual.
