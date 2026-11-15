# Analisis Kebutuhan UAS

## 1. Fitur Lama (dari UTS) yang Dipertahankan
- Validasi: anggaran rencana > 0, realisasi >= 0, input tidak boleh kosong, harus angka.
- Perhitungan selisih dan persentase penyimpangan.
- Status: Hemat, Tepat, Melebihi Anggaran; keterangan Perlu Evaluasi atau Peringatan.
- Rekapitulasi: total rencana, total realisasi, penghematan, kelebihan, persentase penyerapan, penyimpangan terbesar, kondisi kegiatan.

## 2. Fitur Baru
- Menyimpan banyak komponen (array of objects, kapasitas 50).
- Kode komponen unik.
- Dua jenis komponen dengan toleransi berbeda (Tetap 5%, Variabel 10%).
- Cari komponen berdasarkan kode.
- Ubah realisasi dan hitung ulang otomatis.
- Hitung ulang seluruh komponen.
- Menu berulang dan informasi aplikasi.
- Penanganan array kosong, data tidak ditemukan, kode duplikat, dan array penuh.

## 3. Menu

| No | Menu | Method |
|:--:|---|---|
| 1 | Tambahkan Komponen | tambahData() |
| 2 | Tampilkan Seluruh Komponen | tampilkanSemua() |
| 3 | Cari Komponen | cariData() |
| 4 | Ubah Realisasi | ubahData() |
| 5 | Hitung Ulang Seluruh Komponen | hitungUlangSemua() |
| 6 | Tampilkan Rekapitulasi | tampilkanRekapitulasi() |
| 7 | Informasi Aplikasi | informasiAplikasi() |
| 8 | Keluar | menghentikan perulangan menu |

## 4. Data dan Class

| Class | Peran | Atribut utama |
|---|---|---|
| KomponenAnggaran | Parent (abstract) | kode, nama, anggaranRencana, realisasi, selisih, persenPenyimpangan, status, keterangan |
| KomponenTetap | Child, toleransi 5% | mewarisi parent |
| KomponenVariabel | Child, toleransi 10% | mewarisi parent |
| AnggaranManager | Pengelola | daftarData[50], jumlahData |

## 5. Batasan
- Console, bahasa C++, tanpa database, GUI, atau library eksternal.
- Data hilang saat program ditutup (penyimpanan persisten tidak diwajibkan).
- Toleransi ditetapkan kelompok: Tetap 5% dan Variabel 10%, disimpan sebagai konstanta TOLERANSI_TETAP dan TOLERANSI_VARIABEL di awal kode.