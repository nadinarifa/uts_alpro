#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

const double TOLERANSI_TETAP = 5.0;
const double TOLERANSI_VARIABEL = 10.0;
const int KAPASITAS_MAKS = 50;

// ============================================================================
// FUNGSI BANTU VALIDASI INPUT KONSOL
// ============================================================================

string trimTeks(const string& teks) {
    size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == string::npos) {
        return "";
    }
    size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

string bacaTeks(const string& prompt) {
    string masukan;
    while (true) {
        cout << prompt;
        if (!getline(cin, masukan)) {
            cin.clear();
            return "";
        }
        masukan = trimTeks(masukan);
        if (!masukan.empty()) {
            return masukan;
        }
        cout << "[PERINGATAN] Masukan tidak boleh kosong." << endl;
    }
}

double bacaAngka(const string& prompt, double batasBawah, bool wajibLebihDariBatas) {
    while (true) {
        cout << prompt;
        string baris;
        if (!getline(cin, baris)) {
            cin.clear();
            return batasBawah;
        }
        baris = trimTeks(baris);
        if (baris.empty()) {
            cout << "[PERINGATAN] Masukan tidak boleh kosong. Harap isi dengan angka." << endl;
            continue;
        }

        istringstream iss(baris);
        double nilai = 0.0;
        char sisa = '\0';
        if (!(iss >> nilai) || (iss >> sisa)) {
            cout << "[PERINGATAN] Input tidak valid. Harap masukkan angka yang benar." << endl;
            continue;
        }

        if (wajibLebihDariBatas && nilai <= batasBawah) {
            streamsize precLama = cout.precision();
            cout << "[PERINGATAN] Nilai harus lebih dari " << fixed << setprecision(0) << batasBawah << "." << endl;
            cout.precision(precLama);
            continue;
        }
        if (!wajibLebihDariBatas && nilai < batasBawah) {
            streamsize precLama = cout.precision();
            cout << "[PERINGATAN] Nilai tidak boleh kurang dari " << fixed << setprecision(0) << batasBawah << " (tidak boleh negatif)." << endl;
            cout.precision(precLama);
            continue;
        }
        return nilai;
    }
}

int bacaPilihan(const string& prompt, int minPilihan, int maxPilihan) {
    while (true) {
        cout << prompt;
        string baris;
        if (!getline(cin, baris)) {
            cin.clear();
            return maxPilihan;
        }
        baris = trimTeks(baris);
        if (baris.empty()) {
            cout << "[PERINGATAN] Pilihan tidak boleh kosong." << endl;
            continue;
        }

        istringstream iss(baris);
        int pilihan = 0;
        char sisa = '\0';
        if (!(iss >> pilihan) || (iss >> sisa)) {
            cout << "[PERINGATAN] Pilihan harus berupa bilangan bulat (" << minPilihan << "-" << maxPilihan << ")." << endl;
            continue;
        }

        if (pilihan < minPilihan || pilihan > maxPilihan) {
            cout << "[PERINGATAN] Pilihan " << pilihan << " tidak tersedia. Pilih antara "
                 << minPilihan << " sampai " << maxPilihan << "." << endl;
            continue;
        }
        return pilihan;
    }
}

// ============================================================================
// HIERARKI CLASS KOMPONEN ANGGARAN (ANGGOTA 1 - NADIN)
// ============================================================================

class KomponenAnggaran {
private:
    string kode;
    string nama;
    double anggaranRencana;
    double realisasi;
    double selisih;
    double persenPenyimpangan;
    string status;
    string keterangan;

public:
    KomponenAnggaran(string kode, string nama, double anggaranRencana, double realisasi) {
        this->kode = kode;
        this->nama = nama;
        this->anggaranRencana = anggaranRencana;
        this->realisasi = realisasi;
        this->selisih = 0.0;
        this->persenPenyimpangan = 0.0;
        this->status = "-";
        this->keterangan = "-";
    }

    virtual ~KomponenAnggaran() {}

    virtual double getToleransi() const = 0;
    virtual string getJenis() const = 0;
    virtual string infoKhusus() const = 0;

    string getKode() const { return kode; }
    string getNama() const { return nama; }
    double getAnggaranRencana() const { return anggaranRencana; }
    double getRealisasi() const { return realisasi; }
    double getSelisih() const { return selisih; }
    double getPersenPenyimpangan() const { return persenPenyimpangan; }
    string getStatus() const { return status; }
    string getKeterangan() const { return keterangan; }

    void hitung() {
        selisih = realisasi - anggaranRencana;
        persenPenyimpangan = (selisih / anggaranRencana) * 100.0;
        keterangan = "-";

        if (realisasi < anggaranRencana) {
            status = "Hemat";
        } else if (realisasi == anggaranRencana) {
            status = "Tepat";
        } else {
            status = "Melebihi Anggaran";
            if (selisih * 100.0 <= anggaranRencana * getToleransi()) {
                keterangan = "Perlu Evaluasi";
            } else {
                keterangan = "Peringatan";
            }
        }
    }

    bool setRealisasi(double realisasiBaru) {
        if (realisasiBaru < 0) {
            return false;
        }
        realisasi = realisasiBaru;
        hitung();
        return true;
    }

    void tampilBaris(int nomor) const {
        string namaPendek = nama;
        if (namaPendek.length() > 21) {
            namaPendek = namaPendek.substr(0, 21);
        }
        cout << left << setw(4) << nomor
             << setw(7) << kode
             << setw(22) << namaPendek
             << setw(10) << getJenis()
             << right << setw(14) << anggaranRencana
             << setw(14) << realisasi
             << setw(14) << selisih
             << setw(9) << persenPenyimpangan
             << left << "  " << setw(19) << status
             << setw(15) << keterangan << endl;
    }

    void tampilDetail() const {
        cout << "Kode                    : " << kode << endl;
        cout << "Nama Komponen           : " << nama << endl;
        cout << "Jenis                   : " << getJenis() << endl;
        cout << "Toleransi               : " << getToleransi() << "%" << endl;
        cout << "Anggaran Rencana        : Rp" << anggaranRencana << endl;
        cout << "Realisasi               : Rp" << realisasi << endl;
        cout << "Selisih                 : Rp" << selisih << endl;
        cout << "Persentase Penyimpangan : " << persenPenyimpangan << "%" << endl;
        cout << "Status                  : " << status << endl;
        cout << "Keterangan              : " << keterangan << endl;
        cout << "Catatan Jenis           : " << infoKhusus() << endl;
    }
};

class KomponenTetap : public KomponenAnggaran {
public:
    KomponenTetap(string kode, string nama, double anggaranRencana, double realisasi)
        : KomponenAnggaran(kode, nama, anggaranRencana, realisasi) {
        hitung();
    }

    double getToleransi() const { return TOLERANSI_TETAP; }
    string getJenis() const { return "Tetap"; }
    string infoKhusus() const {
        return "Biaya pasti (sewa, honor); batas toleransi ketat";
    }
};

class KomponenVariabel : public KomponenAnggaran {
public:
    KomponenVariabel(string kode, string nama, double anggaranRencana, double realisasi)
        : KomponenAnggaran(kode, nama, anggaranRencana, realisasi) {
        hitung();
    }

    double getToleransi() const { return TOLERANSI_VARIABEL; }
    string getJenis() const { return "Variabel"; }
    string infoKhusus() const {
        return "Biaya berubah mengikuti kebutuhan (konsumsi, dekorasi)";
    }
};

// ============================================================================
// CLASS PENGELOLA ANGGARAN MANAGER (ANGGOTA 2 - BRYANT)
// ============================================================================

class AnggaranManager {
private:
    KomponenAnggaran* daftarData[KAPASITAS_MAKS];
    int jumlahData;

    int cariIndex(const string& kode) const {
        for (int i = 0; i < jumlahData; i++) {
            if (daftarData[i]->getKode() == kode) {
                return i;
            }
        }
        return -1;
    }

    bool tambahKomponenLangsung(int jenis, const string& kode, const string& nama,
                                double rencana, double realisasi) {
        if (jumlahData >= KAPASITAS_MAKS || cariIndex(kode) != -1 ||
            rencana <= 0 || realisasi < 0) {
            return false;
        }
        if (jenis == 1) {
            daftarData[jumlahData] = new KomponenTetap(kode, nama, rencana, realisasi);
        } else if (jenis == 2) {
            daftarData[jumlahData] = new KomponenVariabel(kode, nama, rencana, realisasi);
        } else {
            return false;
        }
        jumlahData++;
        return true;
    }

    void tampilHeaderTabel() const {
        cout << string(130, '-') << endl;
        cout << left << setw(4) << "No"
             << setw(7) << "Kode"
             << setw(22) << "Nama Komponen"
             << setw(10) << "Jenis"
             << right << setw(14) << "Rencana (Rp)"
             << setw(14) << "Realisasi(Rp)"
             << setw(14) << "Selisih (Rp)"
             << setw(9) << "Simp.(%)"
             << left << "  " << setw(19) << "Status"
             << setw(15) << "Keterangan" << endl;
        cout << string(130, '-') << endl;
    }

public:
    AnggaranManager() {
        jumlahData = 0;
        for (int i = 0; i < KAPASITAS_MAKS; i++) {
            daftarData[i] = nullptr;
        }
    }

    ~AnggaranManager() {
        for (int i = 0; i < jumlahData; i++) {
            delete daftarData[i];
            daftarData[i] = nullptr;
        }
    }

    int getJumlahData() const {
        return jumlahData;
    }

    void muatDataContoh() {
        tambahKomponenLangsung(1, "T01", "Sewa Gedung Aula", 5000000, 5000000);
        tambahKomponenLangsung(1, "T02", "Honorarium Pembicara", 3000000, 2800000);
        tambahKomponenLangsung(1, "T03", "Sewa Sound System", 2000000, 2150000);
        tambahKomponenLangsung(1, "T04", "Sewa Proyektor", 1000000, 1040000);
        tambahKomponenLangsung(1, "T05", "Biaya Perizinan", 750000, 750000);
        tambahKomponenLangsung(2, "V01", "Konsumsi Peserta", 4000000, 4300000);
        tambahKomponenLangsung(2, "V02", "Dekorasi Panggung", 1500000, 1250000);
        tambahKomponenLangsung(2, "V03", "Publikasi & Spanduk", 800000, 950000);
        tambahKomponenLangsung(2, "V04", "Perlengkapan & ATK", 1200000, 1050000);
        tambahKomponenLangsung(2, "V05", "Dokumentasi & Media", 1000000, 900000);
    }

    void tambahData() {
        cout << endl << "=== TAMBAH KOMPONEN ANGGARAN ===" << endl;
        if (jumlahData >= KAPASITAS_MAKS) {
            cout << "[GAGAL] Kapasitas penyimpanan penuh (maksimal " << KAPASITAS_MAKS << " komponen)." << endl;
            return;
        }

        string kode = bacaTeks("Kode komponen (unik, misal T06/V06): ");
        if (cariIndex(kode) != -1) {
            cout << "[GAGAL] Kode komponen '" << kode << "' sudah digunakan. Penambahan ditolak." << endl;
            return;
        }

        string nama = bacaTeks("Nama komponen                       : ");
        cout << "Pilih jenis komponen:" << endl;
        cout << "  1. Komponen Tetap (Toleransi " << TOLERANSI_TETAP << "%)" << endl;
        cout << "  2. Komponen Variabel (Toleransi " << TOLERANSI_VARIABEL << "%)" << endl;
        int jenis = bacaPilihan("Pilihan jenis (1/2)                 : ", 1, 2);

        double rencana = bacaAngka("Anggaran rencana (Rp, > 0)          : ", 0.0, true);
        double realisasi = bacaAngka("Realisasi pengeluaran (Rp, >= 0)    : ", 0.0, false);

        if (tambahKomponenLangsung(jenis, kode, nama, rencana, realisasi)) {
            cout << endl << "[BERHASIL] Komponen '" << kode << "' berhasil ditambahkan ("
                 << jumlahData << "/" << KAPASITAS_MAKS << ")." << endl;
            daftarData[jumlahData - 1]->tampilDetail();
        } else {
            cout << "[GAGAL] Terjadi kesalahan saat menyimpan komponen." << endl;
        }
    }

    void tampilkanSemua() const {
        cout << endl << "=== DAFTAR SELURUH KOMPONEN ANGGARAN ===" << endl;
        if (jumlahData == 0) {
            cout << "[INFO] Array masih kosong. Belum ada komponen anggaran yang tersimpan." << endl;
            return;
        }

        tampilHeaderTabel();
        int jumlahTetap = 0;
        int jumlahVariabel = 0;
        for (int i = 0; i < jumlahData; i++) {
            daftarData[i]->tampilBaris(i + 1);
            if (daftarData[i]->getJenis() == "Tetap") {
                jumlahTetap++;
            } else {
                jumlahVariabel++;
            }
        }
        cout << string(130, '-') << endl;
        cout << "Total data tersimpan: " << jumlahData << "/" << KAPASITAS_MAKS
             << " (Komponen Tetap: " << jumlahTetap
             << ", Komponen Variabel: " << jumlahVariabel << ")" << endl;
    }

    void cariData() const {
        cout << endl << "=== CARI KOMPONEN ANGGARAN ===" << endl;
        if (jumlahData == 0) {
            cout << "[INFO] Array masih kosong. Tidak ada data yang dapat dicari." << endl;
            return;
        }

        string kode = bacaTeks("Masukkan kode komponen yang dicari (misal T03): ");
        int idx = cariIndex(kode);
        if (idx == -1) {
            cout << "[INFO] Komponen dengan kode '" << kode << "' tidak ditemukan." << endl;
            return;
        }

        cout << endl << "[DITEMUKAN] Data ditemukan pada indeks array ke-" << idx
             << " (urutan ke-" << (idx + 1) << "):" << endl;
        daftarData[idx]->tampilDetail();
    }

    void ubahData() {
        cout << endl << "=== UBAH REALISASI KOMPONEN ===" << endl;
        if (jumlahData == 0) {
            cout << "[INFO] Array masih kosong. Tidak ada data yang dapat diubah." << endl;
            return;
        }

        string kode = bacaTeks("Masukkan kode komponen yang akan diubah (misal T03): ");
        int idx = cariIndex(kode);
        if (idx == -1) {
            cout << "[INFO] Komponen dengan kode '" << kode << "' tidak ditemukan." << endl;
            return;
        }

        cout << endl << "--- Data Komponen Saat Ini ---" << endl;
        daftarData[idx]->tampilDetail();
        cout << endl;

        double realisasiBaru = bacaAngka("Masukkan realisasi baru (Rp, >= 0): ", 0.0, false);
        if (daftarData[idx]->setRealisasi(realisasiBaru)) {
            cout << endl << "[BERHASIL] Realisasi komponen '" << kode
                 << "' berhasil diperbarui dan dihitung ulang." << endl;
            cout << "--- Data Komponen Setelah Diubah ---" << endl;
            daftarData[idx]->tampilDetail();
        } else {
            cout << "[GAGAL] Realisasi baru tidak valid (negatif ditolak)." << endl;
        }
    }

    void hitungUlangSemua() {
        cout << endl << "=== HITUNG ULANG SELURUH KOMPONEN ===" << endl;
        if (jumlahData == 0) {
            cout << "[INFO] Array masih kosong. Belum ada komponen untuk dihitung ulang." << endl;
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            daftarData[i]->hitung();
        }
        cout << "[BERHASIL] Seluruh " << jumlahData
             << " komponen anggaran telah dihitung ulang." << endl;
        tampilkanSemua();
    }

    void tampilkanRekapitulasi() const {
        cout << endl << "======================================================================" << endl;
        cout << "                 LAPORAN REKAPITULASI ANGGARAN KEGIATAN               " << endl;
        cout << "======================================================================" << endl;

        if (jumlahData == 0) {
            cout << "[INFO] Array masih kosong. Belum ada data untuk direkapitulasi." << endl;
            cout << "======================================================================" << endl;
            return;
        }

        double totalRencana = 0.0;
        double totalRealisasi = 0.0;
        double totalPenghematan = 0.0;
        double totalKelebihan = 0.0;

        int jumlahTetap = 0;
        int jumlahVariabel = 0;
        int jumlahHemat = 0;
        int jumlahTepat = 0;
        int jumlahMelebihi = 0;
        int jumlahPerluEvaluasi = 0;
        int jumlahPeringatan = 0;

        double penyimpanganTerbesar = 0.0;
        string kodeTerbesar = "-";
        string komponenTerbesar = "-";

        double realisasiTertinggi = daftarData[0]->getRealisasi();
        string kodeRealTertinggi = daftarData[0]->getKode();
        string namaRealTertinggi = daftarData[0]->getNama();

        double realisasiTerendah = daftarData[0]->getRealisasi();
        string kodeRealTerendah = daftarData[0]->getKode();
        string namaRealTerendah = daftarData[0]->getNama();

        for (int i = 0; i < jumlahData; i++) {
            KomponenAnggaran* item = daftarData[i];
            double rencana = item->getAnggaranRencana();
            double real = item->getRealisasi();
            double selisih = item->getSelisih();

            totalRencana += rencana;
            totalRealisasi += real;

            if (item->getJenis() == "Tetap") {
                jumlahTetap++;
            } else {
                jumlahVariabel++;
            }

            if (real > realisasiTertinggi) {
                realisasiTertinggi = real;
                kodeRealTertinggi = item->getKode();
                namaRealTertinggi = item->getNama();
            }
            if (real < realisasiTerendah) {
                realisasiTerendah = real;
                kodeRealTerendah = item->getKode();
                namaRealTerendah = item->getNama();
            }

            if (real < rencana) {
                jumlahHemat++;
                totalPenghematan += (rencana - real);
            } else if (real == rencana) {
                jumlahTepat++;
            } else {
                jumlahMelebihi++;
                totalKelebihan += selisih;
                if (item->getKeterangan() == "Perlu Evaluasi") {
                    jumlahPerluEvaluasi++;
                } else {
                    jumlahPeringatan++;
                }
                if (selisih > penyimpanganTerbesar) {
                    penyimpanganTerbesar = selisih;
                    kodeTerbesar = item->getKode();
                    komponenTerbesar = item->getNama();
                }
            }
        }

        double persentasePenyerapan = (totalRencana > 0.0)
            ? (totalRealisasi / totalRencana) * 100.0
            : 0.0;
        double rataRencana = totalRencana / jumlahData;
        double rataRealisasi = totalRealisasi / jumlahData;

        string kondisiKegiatan;
        if (totalRealisasi < totalRencana) {
            kondisiKegiatan = "Hemat";
        } else if (totalRealisasi == totalRencana) {
            kondisiKegiatan = "Sesuai Anggaran";
        } else {
            kondisiKegiatan = "Melebihi Anggaran";
        }

        cout << "Total Komponen Terdata         : " << jumlahData << " komponen"
             << " (Tetap: " << jumlahTetap << ", Variabel: " << jumlahVariabel << ")" << endl;
        cout << "Total Rencana Anggaran         : Rp" << totalRencana << endl;
        cout << "Total Realisasi Pengeluaran    : Rp" << totalRealisasi << endl;
        cout << "Selisih Agregat                : Rp" << (totalRealisasi - totalRencana) << endl;
        cout << "Total Penghematan              : Rp" << totalPenghematan << endl;
        cout << "Total Kelebihan Pengeluaran    : Rp" << totalKelebihan << endl;
        cout << "Persentase Penyerapan          : " << persentasePenyerapan << "%" << endl;
        cout << "Rata-rata Rencana / Komponen   : Rp" << rataRencana << endl;
        cout << "Rata-rata Realisasi / Komponen : Rp" << rataRealisasi << endl;

        cout << endl << "--- Statistik Status Komponen ---" << endl;
        cout << "Komponen Hemat                 : " << jumlahHemat << endl;
        cout << "Komponen Tepat Sasaran         : " << jumlahTepat << endl;
        cout << "Komponen Melebihi Anggaran     : " << jumlahMelebihi
             << " (Perlu Evaluasi: " << jumlahPerluEvaluasi
             << ", Peringatan: " << jumlahPeringatan << ")" << endl;

        cout << endl << "--- Nilai Ekstrem & Kondisi Akhir ---" << endl;
        cout << "Realisasi Tertinggi            : [" << kodeRealTertinggi << "] "
             << namaRealTertinggi << " (Rp" << realisasiTertinggi << ")" << endl;
        cout << "Realisasi Terendah             : [" << kodeRealTerendah << "] "
             << namaRealTerendah << " (Rp" << realisasiTerendah << ")" << endl;
        cout << "Penyimpangan Lebih Terbesar    : ";
        if (penyimpanganTerbesar > 0.0) {
            cout << "[" << kodeTerbesar << "] " << komponenTerbesar
                 << " (+Rp" << penyimpanganTerbesar << ")" << endl;
        } else {
            cout << "- (Tidak ada komponen melebihi anggaran)" << endl;
        }
        cout << "KONDISI KEGIATAN KESELURUHAN   : " << kondisiKegiatan << endl;
        cout << "======================================================================" << endl;
    }

    void informasiAplikasi() const {
        cout << endl << "======================================================================" << endl;
        cout << "                         INFORMASI APLIKASI                           " << endl;
        cout << "======================================================================" << endl;
        cout << "Nama Aplikasi   : Sistem Manajemen Anggaran Kegiatan Versi 2.0 (UAS)" << endl;
        cout << "Mata Kuliah     : Algoritma dan Pengantar Pemrograman (SSI1144)" << endl;
        cout << "Program Studi   : Sistem Informasi - Universitas Ma Chung" << endl;
        cout << "Studi Kasus     : 09 - Manajemen Anggaran Kegiatan Mahasiswa" << endl;
        cout << "Kelompok 09     : 1. Nadin Arifa Salsabila (322610009)" << endl;
        cout << "                     [Parent/Child Class, Hitung, Validasi]" << endl;
        cout << "                  2. Bryant Anthony Kores Obhetan (322610003)" << endl;
        cout << "                     [AnggaranManager, Array, Menu, Cari, Ubah, Rekap]" << endl;
        cout << endl << "--- Aturan Bisnis & Struktur Class ---" << endl;
        cout << "- Parent Class  : KomponenAnggaran (abstract, encapsulation private)" << endl;
        cout << "- Child Class 1 : KomponenTetap (toleransi kelebihan <= " << TOLERANSI_TETAP << "%)" << endl;
        cout << "- Child Class 2 : KomponenVariabel (toleransi kelebihan <= " << TOLERANSI_VARIABEL << "%)" << endl;
        cout << "- Class Pengelola: AnggaranManager (array of objects, maks " << KAPASITAS_MAKS << " data)" << endl;
        cout << "- Ketentuan     : Kode komponen unik; realisasi >= 0; rencana > 0." << endl;
        cout << "                  Data tersimpan di memori selama program berjalan." << endl;
        cout << "======================================================================" << endl;
    }
};

void tampilkanMenu(int jumlahData) {
    cout << endl << "======================================================================" << endl;
    cout << "      SISTEM MANAJEMEN ANGGARAN KEGIATAN VERSI 2.0 (KASUS 09)         " << endl;
    cout << "                [Data Tersimpan: " << jumlahData << "/" << KAPASITAS_MAKS << " Komponen]                   " << endl;
    cout << "======================================================================" << endl;
    cout << "1. Tambahkan Komponen" << endl;
    cout << "2. Tampilkan Seluruh Komponen" << endl;
    cout << "3. Cari Komponen" << endl;
    cout << "4. Ubah Realisasi" << endl;
    cout << "5. Hitung Ulang Seluruh Komponen" << endl;
    cout << "6. Tampilkan Rekapitulasi" << endl;
    cout << "7. Informasi Aplikasi" << endl;
    cout << "8. Keluar" << endl;
    cout << "----------------------------------------------------------------------" << endl;
}

int main() {
    cout << fixed << setprecision(2);
    AnggaranManager manager;

    cout << "======================================================================" << endl;
    cout << "    SELAMAT DATANG DI SISTEM MANAJEMEN ANGGARAN KEGIATAN VERSI 2.0    " << endl;
    cout << "======================================================================" << endl;

    while (true) {
        string muat = bacaTeks("Muat 10 data contoh komponen anggaran awal? (y/t): ");
        if (muat == "y" || muat == "Y") {
            manager.muatDataContoh();
            cout << "[INFO] " << manager.getJumlahData()
                 << " data contoh komponen berhasil dimuat ke array." << endl;
            break;
        } else if (muat == "t" || muat == "T") {
            cout << "[INFO] Aplikasi dimulai dengan array kosong (0/" << KAPASITAS_MAKS << ")." << endl;
            break;
        } else {
            cout << "[PERINGATAN] Pilihan tidak valid. Ketik 'y' atau 't'." << endl;
        }
    }

    int pilihan = 0;
    do {
        tampilkanMenu(manager.getJumlahData());
        pilihan = bacaPilihan("Pilih menu (1-8): ", 1, 8);

        switch (pilihan) {
            case 1:
                manager.tambahData();
                break;
            case 2:
                manager.tampilkanSemua();
                break;
            case 3:
                manager.cariData();
                break;
            case 4:
                manager.ubahData();
                break;
            case 5:
                manager.hitungUlangSemua();
                break;
            case 6:
                manager.tampilkanRekapitulasi();
                break;
            case 7:
                manager.informasiAplikasi();
                break;
            case 8:
                cout << endl << "Terima kasih telah menggunakan Sistem Manajemen Anggaran Kegiatan v2.0." << endl;
                cout << "Program ditutup." << endl;
                break;
            default:
                cout << "[PERINGATAN] Pilihan menu tidak tersedia." << endl;
                break;
        }
    } while (pilihan != 8);

    return 0;
}
