# Implementasi Array of Objects

**Penanggung Jawab Utama:** Bryant Anthony Kores Obhetan (NIM: 322610003)  
**Class Pengelola:** `AnggaranManager`  
**File Implementasi:** `UAS/Source-Code/anggaran_uas.cpp`

---

## 1. Struktur Penyimpanan Array of Objects

Pada versi UTS, data setiap komponen hanya disimpan dalam variabel tunggal sehingga tertimpa pada iterasi berikutnya. Pada versi UAS, `AnggaranManager` menyimpan kumpulan object turunan `KomponenAnggaran` menggunakan **array statis berkapasitas 50 elemen** dan variabel penghitung `jumlahData`:

```cpp
const int KAPASITAS_MAKS = 50;

class AnggaranManager {
private:
    KomponenAnggaran* daftarData[KAPASITAS_MAKS];
    int jumlahData;
    ...
};
```

### Karakteristik Struktur
- **Bukan Array Paralel:** Seluruh atribut (`kode`, `nama`, `anggaranRencana`, `realisasi`, `selisih`, `persenPenyimpangan`, `status`, `keterangan`) dibungkus di dalam satu object, bukan dipisah ke array paralel.
- **Polimorfisme via Pointer Parent Class:** Karena `daftarData` bertipe `KomponenAnggaran*`, satu array yang sama dapat menampung object `KomponenTetap` maupun `KomponenVariabel` secara bersamaan.
- **Manajemen Memori:** Constructor menginisialisasi `jumlahData = 0` dan seluruh elemen array menjadi `nullptr`, sedangkan destructor `~AnggaranManager()` membebaskan seluruh object (`delete daftarData[i]`) saat program selesai agar tidak terjadi kebocoran memori.

---

## 2. Operasi Tambah Data (`tambahData`)

Penambahan komponen baru melalui alur validasi bertingkat:
1. **Cek Kapasitas Penuh:** Jika `jumlahData >= KAPASITAS_MAKS` (50), penambahan ditolak dengan pesan `[GAGAL] Kapasitas penyimpanan penuh`.
2. **Cek Kode Unik:** Memanggil `cariIndex(kode)`. Jika hasilnya bukan `-1`, berarti kode sudah digunakan sehingga penambahan ditolak (`[GAGAL] Kode komponen '...' sudah digunakan`).
3. **Validasi Input:** Memastikan nama komponen tidak kosong (`bacaTeks`), pilihan jenis `1` atau `2` (`bacaPilihan`), `anggaranRencana > 0`, dan `realisasi >= 0` (`bacaAngka`).
4. **Instansiasi & Penyimpanan:** Membuat object `new KomponenTetap(...)` atau `new KomponenVariabel(...)`, menyimpannya di `daftarData[jumlahData]`, lalu menaikkan `jumlahData++`.

---

## 3. Penelusuran Array (`tampilkanSemua` & `tampilHeaderTabel`)

Penelusuran seluruh isi array dilakukan dengan perulangan `for (int i = 0; i < jumlahData; i++)`:
- **Penanganan Array Kosong:** Jika `jumlahData == 0`, program langsung menampilkan `[INFO] Array masih kosong. Belum ada komponen anggaran yang tersimpan.`
- **Pemanggilan Polimorfik:** Setiap elemen dipanggil melalui `daftarData[i]->tampilBaris(i + 1)`, sekaligus menghitung jumlah `KomponenTetap` dan `KomponenVariabel` yang tersimpan.

---

## 4. Pencarian Linear (`cariIndex` & `cariData`)

Pencarian komponen berdasarkan kode menggunakan algoritma **Linear Search** (pencarian beruntun dari indeks `0` sampai `jumlahData - 1`):

```cpp
int cariIndex(const string& kode) const {
    for (int i = 0; i < jumlahData; i++) {
        if (daftarData[i]->getKode() == kode) {
            return i;
        }
    }
    return -1;
}
```

- Jika array kosong (`jumlahData == 0`), `cariData()` menampilkan pesan array kosong tanpa memproses pencarian.
- Jika kode ditemukan (`idx != -1`), program menampilkan posisi indeks array (`idx`) serta detail lengkap komponen melalui `daftarData[idx]->tampilDetail()`.
- Jika tidak ditemukan (`idx == -1`), program menampilkan `[INFO] Komponen dengan kode '...' tidak ditemukan.`

---

## 5. Perubahan Data & Perhitungan Ulang (`ubahData` & `hitungUlangSemua`)

- **`ubahData()`:** Mencari kode melalui `cariIndex(kode)`. Jika ditemukan, program menampilkan rincian data saat ini, meminta realisasi baru (`>= 0`), lalu memanggil `daftarData[idx]->setRealisasi(realisasiBaru)`. Method `setRealisasi()` secara otomatis menolak nilai negatif dan memanggil `hitung()` untuk memperbarui `selisih`, `persenPenyimpangan`, `status`, dan `keterangan`.
- **`hitungUlangSemua()`:** Menelusuri seluruh array dan memanggil `daftarData[i]->hitung()` untuk menyegarkan kalkulasi seluruh komponen, lalu menampilkan tabel terbarunya.

---

## 6. Rekapitulasi dari Array (`tampilkanRekapitulasi`)

Berbeda dengan UTS yang menggunakan variabel akumulator permanen saat input, versi UAS menghitung ulang seluruh rekapitulasi secara *fresh* dengan menelusuri `daftarData[0 .. jumlahData - 1]`:
- Menjumlahkan `totalRencana`, `totalRealisasi`, `totalPenghematan`, dan `totalKelebihan`.
- Menghitung `persentasePenyerapan = (totalRealisasi / totalRencana) * 100.0` (dengan proteksi `totalRencana > 0`).
- Menghitung rata-rata rencana dan rata-rata realisasi per komponen.
- Menentukan realisasi tertinggi, realisasi terendah, dan penyimpangan pembengkakan nominal terbesar.
- Menghitung jumlah komponen berdasarkan jenis (`Tetap`, `Variabel`) serta kategori (`Hemat`, `Tepat`, `Melebihi Anggaran`, `Perlu Evaluasi`, `Peringatan`).
- Menetapkan **Kondisi Kegiatan Keseluruhan** (`Hemat`, `Sesuai Anggaran`, atau `Melebihi Anggaran`).

---

## 7. Ringkasan Kondisi Batas yang Ditangani

| Kondisi Batas | Lokasi Penanganan | Perilaku Program |
|---|---|---|
| **Array Kosong (`jumlahData == 0`)** | `tampilkanSemua()`, `cariData()`, `ubahData()`, `hitungUlangSemua()`, `tampilkanRekapitulasi()` | Menampilkan pesan informatif tanpa *crash* atau pembagian dengan nol |
| **Array Penuh (`jumlahData == 50`)** | `tambahData()`, `tambahKomponenLangsung()` | Menolak penambahan data baru dengan pesan kapasitas penuh |
| **Kode Duplikat (`cariIndex(kode) != -1`)** | `tambahData()`, `tambahKomponenLangsung()` | Menolak kode yang sudah terdaftar di array |
| **Data Tidak Ditemukan (`idx == -1`)** | `cariData()`, `ubahData()` | Menampilkan pesan data tidak ditemukan dan kembali ke menu |
