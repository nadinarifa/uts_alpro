# Pengujian Aplikasi UAS (15 Skenario Wajib)

**Penanggung Jawab Pengujian Integrasi:** Bryant Anthony Kores Obhetan (NIM: 322610003)  
**Target Pengujian:** `UAS/Source-Code/anggaran_uas.cpp` (dikompilasi dengan `g++ -Wall -Wextra -std=c++17`)

---

## 1. Tabel 15 Skenario Pengujian Integrasi

Seluruh 15 skenario uji minimum sesuai ketentuan UAS telah dijalankan langsung terhadap berkas eksekusi `anggaran_uas.exe`.

| No. | Fitur / Skenario | Masukan Uji | Hasil Diharapkan | Hasil Aktual | Status |
|:---:|---|---|---|---|:---:|
| 1 | **Tambah data normal** | Mulai kosong (`t`), pilih menu `1`, kode `V10`, nama `Konsumsi Panitia`, jenis `2` (Variabel), rencana `1000000`, realisasi `1075000` | Object `KomponenVariabel` tersimpan di indeks 0 (`1/50`), selisih `+75000.00`, simpangan `7.50%`, status `Melebihi Anggaran`, keterangan `Perlu Evaluasi` | Komponen `V10` tersimpan (`1/50`) dan rincian `tampilDetail()` tercetak sesuai harapan | **Berhasil** |
| 2 | **Kode duplikat** | Setelah `T10` tersimpan, pilih menu `1` lalu masukkan kode `T10` | Program menolak kode duplikat dan tidak menambah `jumlahData` | Tercetak `[GAGAL] Kode komponen 'T10' sudah digunakan. Penambahan ditolak.` dan jumlah data tetap | **Berhasil** |
| 3 | **Array penuh** | Muat 10 data contoh (`y`), tambah 40 komponen (`K11`–`K50`) hingga `50/50`, lalu pilih menu `1` | Program menolak penambahan ke-51 dan menampilkan pesan kapasitas penuh (maksimal 50) | Tercetak `[GAGAL] Kapasitas penyimpanan penuh (maksimal 50 komponen).` | **Berhasil** |
| 4 | **Array kosong** | Mulai kosong (`t`), jalankan menu `2`, `3`, `4`, `5`, `6` secara berurutan | Semua menu menangani array kosong dengan pesan informatif tanpa *crash* atau pembagian nol | Seluruh 5 menu mencetak pesan `[INFO] Array masih kosong...` dengan aman | **Berhasil** |
| 5 | **Tampilkan array berisi data** | Muat 10 data contoh (`y`), pilih menu `2` | Tabel seluruh 10 komponen tampil sejajar beserta ringkasan `10/50 (Komponen Tetap: 5, Komponen Variabel: 5)` | Tabel 10 komponen dan ringkasan jenis tampil rapi dan akurat | **Berhasil** |
| 6 | **Cari data tersedia** | Pada 10 data contoh, pilih menu `3`, masukkan kode `T03` | Linear search menemukan `T03` di indeks `2` (urutan ke-3) dan mencetak detailnya | Tercetak `[DITEMUKAN] Data ditemukan pada indeks array ke-2 (urutan ke-3)` beserta detail `Sewa Sound System` | **Berhasil** |
| 7 | **Cari data tidak tersedia** | Pilih menu `3`, masukkan kode `X99` | Program melaporkan kode `X99` tidak ditemukan tanpa menghentikan program | Tercetak `[INFO] Komponen dengan kode 'X99' tidak ditemukan.` dan kembali ke menu | **Berhasil** |
| 8 | **Ubah data tersedia** | Pilih menu `4`, kode `T03` (rencana `2000000`, lama `2150000`), ubah realisasi baru menjadi `1900000` | Realisasi berubah ke `Rp1900000.00`, selisih `-Rp100000.00` (`-5.00%`), status otomatis berubah dari `Melebihi Anggaran` (`Peringatan`) ke `Hemat` (`-`) | Tercetak `[BERHASIL] Realisasi komponen 'T03' berhasil diperbarui dan dihitung ulang.` dengan status baru `Hemat` | **Berhasil** |
| 9 | **Ubah data tidak tersedia** | Pilih menu `4`, masukkan kode `Z99` | Program melaporkan komponen tidak ditemukan dan kembali ke menu | Tercetak `[INFO] Komponen dengan kode 'Z99' tidak ditemukan.` | **Berhasil** |
| 10 | **Input negatif** | Pada menu `1` masukkan rencana `-500` dan realisasi `-100`; pada menu `4` masukkan realisasi baru `-200` | Rencana `<= 0` ditolak; realisasi `< 0` ditolak di `bacaAngka()` maupun `setRealisasi()` | Tercetak `[PERINGATAN] Nilai harus lebih dari 0.` dan `[PERINGATAN] Nilai tidak boleh kurang dari 0 (tidak boleh negatif).` | **Berhasil** |
| 11 | **Pilihan menu tidak valid** | Pada menu utama masukkan `0`, `9`, dan `abc` | Semua pilihan di luar `1-8` atau non-angka ditolak tanpa menghentikan program | Tercetak `[PERINGATAN] Pilihan ... tidak tersedia` dan `[PERINGATAN] Pilihan harus berupa bilangan bulat (1-8).` | **Berhasil** |
| 12 | **Perhitungan child class 1 (`KomponenTetap`)** | Input `T10` (Tetap, toleransi 5%), rencana `1000000`, realisasi `1075000` (+7.50%) | Karena `7.50% > 5.00%`, status `Melebihi Anggaran` dan keterangan `Peringatan` | Detail `T10` menampilkan `Toleransi: 5.00%`, `Status: Melebihi Anggaran`, `Keterangan: Peringatan` | **Berhasil** |
| 13 | **Perhitungan child class 2 (`KomponenVariabel`)** | Input `V10` (Variabel, toleransi 10%), rencana `1000000`, realisasi `1075000` (+7.50%) | Karena `7.50% <= 10.00%`, status `Melebihi Anggaran` dan keterangan `Perlu Evaluasi` | Detail `V10` menampilkan `Toleransi: 10.00%`, `Status: Melebihi Anggaran`, `Keterangan: Perlu Evaluasi` | **Berhasil** |
| 14 | **Rekapitulasi beberapa object** | Pada 10 data contoh setelah `T03` diubah ke `1900000`, pilih menu `6` | Rekap menghitung ulang dari array: Total Rencana `Rp20250000.00`, Realisasi `Rp19940000.00`, Penyerapan `98.47%`, Hemat `5`, Tepat `2`, Melebihi `3`, Kondisi `Hemat` | Seluruh angka agregat, rata-rata, nilai ekstrem (`T01` tertinggi, `T05` terendah, `V01` penyimpangan terbesar `+Rp300000.00`), dan kondisi akhir tercetak akurat | **Berhasil** |
| 15 | **Keluar dari aplikasi** | Pilih menu `8` | Loop menu berhenti, pesan penutup tercetak, aplikasi keluar dengan *exit code* `0` | Tercetak `Program ditutup.` dan aplikasi berhenti bersih dengan *exit code* `0` | **Berhasil** |

---

## 2. Daftar Kesalahan yang Ditemukan dan Perbaikan Selama Pengujian

| No. | Bagian Kode | Kesalahan / Temuan | Dampak | Perbaikan yang Dilakukan |
|:---:|---|---|---|---|
| 1 | `bacaAngka()` | Pemanggilan `cout << setprecision(0)` untuk mencetak pesan batas bawah mengubah presisi `cout` global secara permanen dari `2` menjadi `0` | Output nominal Rupiah setelah pesan peringatan kehilangan 2 angka di belakang koma | Menyimpan `streamsize precLama = cout.precision();` sebelum mengubah presisi dan memulihkannya dengan `cout.precision(precLama);` |
| 2 | Pembacaan input menu & angka | Pencampuran `cin >>` dan `getline()` berisiko menyisakan karakter `\n` atau menerima input parsial seperti `12abc` | Input teks berikutnya terlewati atau angka terbaca sebagian | Menyeragamkan seluruh pembacaan melalui `getline(cin, baris)` + `istringstream` dengan pengecekan karakter sisa `(iss >> sisa)` |
| 3 | Manajemen memori `AnggaranManager` | Pointer `KomponenAnggaran*` dialokasikan dengan `new` setiap `tambahData()` | Berpotensi menimbulkan *memory leak* bila tidak dibebaskan saat program selesai | Menambahkan destructor `~AnggaranManager()` yang memanggil `delete daftarData[i]` untuk seluruh elemen aktif |
| 4 | Keterbacaan pengujian kondisi kosong | Jika data contoh langsung dimuat paksa tanpa opsi, penguji kesulitan menguji kondisi array kosong lewat menu | Skenario uji array kosong harus memodifikasi kode terlebih dahulu | Menambahkan pertanyaan interaktif di awal (`Muat 10 data contoh komponen anggaran awal? (y/t):`) sehingga mode kosong maupun mode 10 data contoh dapat langsung diuji |
