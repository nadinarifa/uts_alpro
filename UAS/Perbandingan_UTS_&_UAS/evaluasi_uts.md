# Evaluasi Program UTS

Berikut kekurangan program UTS yang ditemukan, dampaknya, dan perbaikannya di UAS.

| No | Bagian UTS | Kekurangan | Dampak | Perbaikan UAS |
|:--:|---|---|---|---|
| 1 | Penyimpanan data (variabel tunggal anggaranRencana dan realisasi) | Data komponen sebelumnya tertimpa saat komponen berikutnya diinput | Daftar komponen tidak bisa ditampilkan lagi | Data disimpan dalam array of objects (KomponenAnggaran*[50]) |
| 2 | Perulangan do...while untuk input | Program hanya bisa memasukkan data, tidak ada pilihan lain | Pengguna tidak bisa melihat atau memeriksa data yang sudah masuk | Menu yang berulang dengan 8 pilihan |
| 3 | Tidak ada pencarian | Komponen tertentu tidak bisa dicari | Bendahara tidak bisa memeriksa satu pos anggaran dengan cepat | Pencarian berdasarkan kode komponen |
| 4 | Tidak ada perubahan data | Salah input realisasi tidak bisa diperbaiki | Harus menjalankan ulang program dan mengisi semua data dari awal | Menu Ubah Realisasi, hasilnya dihitung ulang otomatis |
| 5 | Rekap memakai variabel penghitung | Rekap tersebar di main() dan hanya dihitung saat data dimasukkan | Sulit dirawat dan tidak bisa dihitung ulang setelah data berubah | Rekap dihitung dari seluruh isi array lewat method tampilkanRekapitulasi() |
| 6 | Satu batas toleransi 10% untuk semua komponen | Biaya tetap dan biaya variabel diperlakukan sama | Kelebihan kecil pada biaya tetap tidak ditandai | Dua child class: KomponenTetap (batas 5%) dan KomponenVariabel (batas 10%) |
| 7 | Tidak ada pengecekan kode | Komponen tidak punya identitas | Data ganda tidak terdeteksi | Setiap komponen punya kode yang unik, kode ganda ditolak |
| 8 | Validasi input di Modul A, Modul B, dan Integrasi | Kode validasi (cin.fail, cin.clear, cin.ignore) ditulis berulang di tiga tempat | Mudah salah dan sulit dirawat; menjadi sumber bug buffer dan infinite loop pada log kesalahan UTS | Dibuat fungsi bantu bacaTeks, bacaAngka, dan bacaPilihan yang dipakai di mana saja |
| 9 | Program gabungan (Integrasi) | Semua langkah (input, hitung, rekap, cetak) ditulis menumpuk dalam satu main() | Kode panjang, sulit dicari kesalahannya, dan sulit dites per bagian | Dipecah menjadi class dan method, masing-masing punya satu tugas (misalnya hitung() dan setRealisasi()) |

## Kesimpulan

Program UTS sudah benar dalam perhitungan dan rekap, tetapi hanya bisa memproses data satu per satu tanpa menyimpannya. Di UAS, data disimpan dalam array of objects, kode dipecah menjadi class, dan pengguna bisa mencari, mengubah, dan merekap data lewat menu.
