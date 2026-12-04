# Class Diagram

![Class Diagram](class_diagram.png)

## Cara Membaca Diagram

- Tanda minus (-) berarti private, tanda plus (+) berarti public.
- Panah segitiga kosong menunjukkan pewarisan (inheritance): KomponenTetap dan KomponenVariabel mewarisi KomponenAnggaran.
- Garis dengan belah ketupat kosong menunjukkan AnggaranManager menyimpan 0 sampai 50 object KomponenAnggaran.
- Tanda bintang (*) pada method berarti method virtual yang wajib diisi oleh child class.

## Penjelasan

- KomponenAnggaran adalah parent class. Semua atributnya private (encapsulation) dan diakses lewat getter. Nilai realisasi hanya diubah lewat setRealisasi(), yang menolak nilai negatif lalu memanggil hitung().
- hitung() berisi logika perhitungan dari Modul A UTS (selisih, persentase, status, keterangan). Batas "Perlu Evaluasi" diambil dari getToleransi(), sehingga hasilnya bergantung pada child class yang dipakai.
- getToleransi(), getJenis(), dan infoKhusus() adalah method virtual. Tiap child wajib mengisinya dengan nilai sendiri.
- KomponenTetap memakai toleransi 5%. KomponenVariabel memakai toleransi 10%.
- AnggaranManager memiliki array KomponenAnggaran*[50]. Satu array bisa berisi object KomponenTetap maupun KomponenVariabel.
- Diagram ini dirancang sebagai acuan sebelum source code final dibuat.
