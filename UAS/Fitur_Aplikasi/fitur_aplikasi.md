# Fitur Aplikasi Sistem Manajemen Anggaran Kegiatan Versi 2.0

**Penanggung Jawab Utama Menu & Integrasi:** Bryant Anthony Kores Obhetan (NIM: 322610003)

Aplikasi dijalankan melalui console/terminal dengan menu berulang (`do ... while`) yang terus tampil sampai pengguna memilih menu **8 (Keluar)**. Di awal program, pengguna dapat memilih untuk memuat 10 data contoh awal (`y`) atau memulai dengan array kosong (`t`).

---

## Ringkasan 8 Menu Utama

| No | Nama Menu | Method Pengelola | Penjelasan Singkat |
|:--:|---|---|---|
| 1 | Tambahkan Komponen | `tambahData()` | Menambahkan object `KomponenTetap` atau `KomponenVariabel` ke array dengan validasi kode unik dan kapasitas penuh |
| 2 | Tampilkan Seluruh Komponen | `tampilkanSemua()` | Menampilkan seluruh isi array dalam bentuk tabel terformat lengkap dengan jumlah Tetap dan Variabel |
| 3 | Cari Komponen | `cariData()` | Mencari komponen berdasarkan kode menggunakan Linear Search (`cariIndex()`) |
| 4 | Ubah Realisasi | `ubahData()` | Memperbarui realisasi komponen melalui `setRealisasi()` dan menghitung ulang selisih, persentase, status, serta keterangan secara otomatis |
| 5 | Hitung Ulang Seluruh Komponen | `hitungUlangSemua()` | Memanggil `hitung()` pada seluruh object di array dan menampilkan tabel terbaru |
| 6 | Tampilkan Rekapitulasi | `tampilkanRekapitulasi()` | Menghitung agregasi langsung dari array (total, rata-rata, realisasi tertinggi/terendah, penyimpangan terbesar, dan kondisi kegiatan) |
| 7 | Informasi Aplikasi | `informasiAplikasi()` | Menampilkan identitas proyek, anggota kelompok, struktur class, dan aturan toleransi |
| 8 | Keluar | *(Loop termination)* | Menghentikan perulangan menu dan membebaskan memori object via destructor `~AnggaranManager()` |

---

## Penjelasan dan Tangkapan Layar Setiap Menu

### 1. Menu 1 — Tambahkan Komponen
Pengguna memasukkan kode unik (misal `T06`), nama komponen, jenis komponen (`1` Tetap toleransi 5%, `2` Variabel toleransi 10%), anggaran rencana (`> 0`), dan realisasi (`>= 0`). Sistem menolak penambahan apabila array sudah penuh (`50/50`) atau kode sudah digunakan.

![Menu 1 Tambah Komponen](gambar/menu1_tambah.png)

### 2. Menu 2 — Tampilkan Seluruh Komponen
Menampilkan tabel terstruktur dari indeks `0` sampai `jumlahData - 1` menggunakan method polimorfik `tampilBaris()`. Jika array masih kosong (`jumlahData == 0`), program menampilkan pesan informatif.

![Menu 2 Tampilkan Seluruh Komponen](gambar/menu2_tampil.png)

### 3. Menu 3 — Cari Komponen
Menerima input kode komponen lalu menelusuri array secara linear (`cariIndex()`). Jika ditemukan, program menampilkan posisi indeks array dan detail lengkap via `tampilDetail()`. Jika tidak ditemukan, program memberi notifikasi tanpa menghentikan aplikasi.

![Menu 3 Cari Komponen](gambar/menu3_cari.png)

### 4. Menu 4 — Ubah Realisasi
Mencari komponen berdasarkan kode, menampilkan data sebelumnya, lalu meminta nominal realisasi baru (`>= 0`). Nilai negatif ditolak oleh `bacaAngka()` maupun `setRealisasi()`. Setelah diperbarui, atribut `selisih`, `persenPenyimpangan`, `status`, dan `keterangan` dihitung ulang otomatis.

![Menu 4 Ubah Realisasi](gambar/menu4_ubah.png)

### 5. Menu 5 — Hitung Ulang Seluruh Komponen
Melakukan iterasi pada seluruh array dan mengeksekusi `daftarData[i]->hitung()`, memastikan seluruh hasil kalkulasi sinkron, kemudian mencetak tabel ringkasan terbaru.

![Menu 5 Hitung Ulang Seluruh Komponen](gambar/menu5_hitung_ulang.png)

### 6. Menu 6 — Tampilkan Rekapitulasi
Menghitung ringkasan anggaran secara menyeluruh dari isi array: total rencana, total realisasi, selisih agregat, total penghematan, total kelebihan, persentase penyerapan, rata-rata per komponen, statistik kategori (`Hemat`, `Tepat`, `Melebihi Anggaran`), realisasi tertinggi/terendah, penyimpangan lebih terbesar, dan **Kondisi Kegiatan Keseluruhan**.

![Menu 6 Tampilkan Rekapitulasi](gambar/menu6_rekap.png)

### 7. Menu 7 — Informasi Aplikasi
Menampilkan metadata aplikasi versi 2.0, pembagian peran anggota kelompok, batas toleransi tiap child class, serta batasan kapasitas penyimpanan memori.

![Menu 7 Informasi Aplikasi](gambar/menu7_info.png)

### 8. Menu 8 — Keluar
Menghentikan perulangan menu secara bersih dan menutup aplikasi dengan aman (destructor `~AnggaranManager()` otomatis menghapus seluruh object yang dialokasikan).

![Menu 8 Keluar](gambar/menu8_keluar.png)
