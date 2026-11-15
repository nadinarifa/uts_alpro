# Implementasi OOP

Bagian ini menjelaskan bagaimana konsep OOP (Object-Oriented Programming) dipakai pada program anggaran kegiatan versi UAS.

## 1. Class dan Object

Class adalah cetakan, object adalah hasil cetakannya. Dalam program ini, cetakannya adalah "komponen anggaran", dan hasilnya adalah komponen nyata seperti Sewa Gedung atau Konsumsi.

| Class | Peran |
|---|---|
| KomponenAnggaran | Parent class. Menyimpan atribut dan logika perhitungan yang sama untuk semua komponen |
| KomponenTetap | Child class. Untuk biaya pasti (sewa, honor), batas toleransi 5% |
| KomponenVariabel | Child class. Untuk biaya yang berubah-ubah (konsumsi, dekorasi), batas toleransi 10% |
| AnggaranManager | Class pengelola. Menyimpan array berisi object dan menjalankan fitur menu |

## 2. Atribut

Atribut adalah data yang dimiliki sebuah object.

| Class | Atribut |
|---|---|
| KomponenAnggaran | kode, nama, anggaranRencana, realisasi, selisih, persenPenyimpangan, status, keterangan |
| AnggaranManager | daftarData (array object) dan jumlahData (banyak data yang tersimpan) |

## 3. Constructor

Constructor adalah method khusus yang otomatis berjalan saat object dibuat, dan tugasnya mengisi atribut awal.

    KomponenAnggaran(string kode, string nama, double anggaranRencana, double realisasi)

Constructor pada child class memanggil constructor parent, lalu langsung menghitung selisih dan status lewat hitung():

    KomponenTetap(string kode, string nama, double anggaranRencana, double realisasi)
        : KomponenAnggaran(kode, nama, anggaranRencana, realisasi) {
        hitung();
    }

## 4. Encapsulation (Access Modifier)

Encapsulation berarti data dilindungi, dan hanya bisa diubah lewat jalur yang sudah ditentukan.

- Semua atribut KomponenAnggaran bersifat private, artinya tidak bisa diubah langsung dari luar class.
- Atribut dibaca lewat getter, misalnya getKode() dan getStatus().
- Realisasi hanya bisa diubah lewat setRealisasi(), yang menolak nilai negatif lalu menghitung ulang:

    bool setRealisasi(double realisasiBaru) {
        if (realisasiBaru < 0) {
            return false;
        }
        realisasi = realisasiBaru;
        hitung();
        return true;
    }

- Method yang dipakai dari luar bersifat public. Method bantu cariIndex() di AnggaranManager bersifat private karena hanya dipakai di dalam class itu sendiri.

## 5. Method

Method adalah tugas yang bisa dilakukan sebuah object.

| Kebutuhan | Method |
|---|---|
| Menampilkan | tampilBaris(), tampilDetail(), tampilkanSemua() |
| Menghitung | hitung() |
| Mengubah | setRealisasi(), ubahData() |
| Memvalidasi | setRealisasi(), bacaAngka(), bacaTeks() |
| Menghasilkan informasi | getJenis(), infoKhusus(), tampilkanRekapitulasi() |

## 6. Inheritance (Pewarisan)

KomponenTetap dan KomponenVariabel mewarisi semua atribut dan method dari KomponenAnggaran, jadi tidak perlu menulis ulang. Tiap child hanya mengisi tiga method yang berbeda (ditandai virtual pada parent):

| Method | KomponenTetap | KomponenVariabel |
|---|---|---|
| getToleransi() | 5% | 10% |
| getJenis() | "Tetap" | "Variabel" |
| infoKhusus() | Biaya pasti, batas ketat | Biaya berubah mengikuti kebutuhan |

Karena hitung() memakai getToleransi(), kelebihan yang sama bisa menghasilkan keterangan berbeda tergantung jenis komponennya.

Contoh: kelebihan 7,5% pada KomponenTetap menjadi "Peringatan" (di atas 5%), tetapi pada KomponenVariabel menjadi "Perlu Evaluasi" (di bawah 10%).

## 7. Hubungan dengan Class Pengelola

AnggaranManager menyimpan array berisi object KomponenAnggaran dan memanggil method-nya, misalnya daftarData[i]->hitung(). Hubungan ini digambarkan di class diagram.

## 8. Contoh Pembuatan Object

    KomponenTetap sewa("T03", "Sewa Sound System", 2000000, 2150000);
    KomponenVariabel konsumsi("V01", "Konsumsi", 4000000, 4300000);

Dua baris itu membuat dua object. sewa adalah object dari KomponenTetap, konsumsi adalah object dari KomponenVariabel. Keduanya punya atribut yang sama (kode, nama, rencana, realisasi), tetapi toleransinya berbeda karena jenis class-nya berbeda.

Pada aplikasi, object dibuat dengan new saat pengguna menambah komponen, lalu disimpan di array daftarData (lihat Implementasi Array).