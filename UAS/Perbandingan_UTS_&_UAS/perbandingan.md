# Perbandingan UTS dan UAS

Studi Kasus 09: Sistem Pemeriksaan Anggaran Kegiatan Mahasiswa (UTS) dikembangkan menjadi Sistem Manajemen Anggaran Kegiatan Versi 2.0 (UAS).

## 1. Tangkapan Layar

| UTS (program prosedural) | UAS (aplikasi berbasis menu) |
|---|---|
| ![Input dan hasil UTS](gambar/uts_input_hasil.png) | ![Menu utama UAS](gambar/uas_menu_utama.png) |
| ![Rekap UTS](gambar/uts_rekap.png) | ![Tampil seluruh komponen UAS](gambar/uas_tampil_semua.png) |
| | ![Rekap UAS](gambar/uas_rekap.png) |

Pada UTS, pengguna mengisi satu komponen, melihat hasilnya, lalu mengulang. Rekap muncul sekali di akhir. Pada UAS, pengguna memilih menu dan bisa melihat seluruh komponen kapan saja.

## 2. Fitur

| Fitur | UTS | UAS |
|---|---|---|
| Input komponen | Ada | Ada (lewat menu, dengan pilihan jenis Tetap atau Variabel) |
| Hitung selisih, persentase, status, keterangan | Ada | Ada |
| Validasi input | Ada | Ada (ditambah kode unik dan kapasitas penuh) |
| Menyimpan banyak komponen | Tidak ada | Ada (array of objects, kapasitas 50) |
| Menampilkan seluruh komponen | Tidak ada | Ada |
| Mencari komponen | Tidak ada | Ada (berdasarkan kode) |
| Mengubah realisasi | Tidak ada | Ada (dihitung ulang otomatis) |
| Rekapitulasi | Ada (saat program selesai) | Ada (kapan saja lewat menu, dihitung dari array) |
| Batas toleransi | 10% untuk semua | Tetap 5%, Variabel 10% |
| Menu berulang | Tidak ada (hanya tanya y/t) | Ada, 8 pilihan |

## 3. Struktur Program

| Aspek | UTS | UAS |
|---|---|---|
| Susunan kode | Satu main() berisi semua langkah | Tiga jenis class (parent, child, pengelola) dan main() yang hanya menampilkan menu |
| Penyimpanan data | Variabel tunggal (anggaranRencana, realisasi, dst.) | Atribut dalam object, disimpan di array |
| Alur program | Linier: input, hitung, ulang, rekap | Menu berulang: pengguna memilih fitur |
| Rekap | Variabel penghitung (jumlahHemat, totalRencana, dst.) | Menelusuri seluruh isi array |
| Pengulangan kode validasi | Ditulis di tiga tempat | Satu fungsi bantu untuk tiap jenis input |
| Berkas | Modul-A, Modul-B, dan Integrasi | UAS/Source-Code/anggaran_uas.cpp |

## 4. Evaluasi

Kekurangan program UTS, dampaknya, dan perbaikannya ada di file evaluasi_uts.md (9 butir). Ringkasannya: data tertimpa dan tidak tersimpan, tidak ada pencarian dan perubahan data, rekap bergantung variabel penghitung, satu batas toleransi untuk semua jenis komponen, validasi ditulis berulang, dan seluruh langkah menumpuk dalam satu main().

## 5. Perubahan dari Prosedural ke OOP

| Pada UTS (prosedural) | Pada UAS (OOP) |
|---|---|
| Variabel tunggal (namaKomponen, anggaranRencana, realisasi) | Atribut di dalam class KomponenAnggaran |
| Logika Modul A di dalam main() | Method hitung() di class KomponenAnggaran |
| Logika Modul B di dalam main() | Method tampilkanRekapitulasi() di class AnggaranManager |
| Satu data per proses | Banyak object disimpan di array daftarData |
| Satu batas toleransi 10% | Method getToleransi() yang berbeda pada tiap child class |
| Variabel bisa diubah dari mana saja | Atribut private, diubah lewat setRealisasi() yang memvalidasi nilai |

Contoh perubahannya, perhitungan selisih dan status:

UTS (di dalam main):

    selisih = realisasi - anggaranRencana;
    if (realisasi < anggaranRencana) {
        status = "Hemat";
    }

UAS (di dalam class KomponenAnggaran):

    void hitung() {
        selisih = realisasi - anggaranRencana;
        if (realisasi < anggaranRencana) {
            status = "Hemat";
        }
        ...
    }

Rumus dan aturan statusnya sama. Yang berubah adalah tempatnya: dari main() ke method milik object, sehingga bisa dipanggil ulang kapan saja (misalnya saat realisasi diubah).
