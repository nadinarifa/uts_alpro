#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const double TOLERANSI_TETAP = 5.0;
const double TOLERANSI_VARIABEL = 10.0;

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

int main() {
    cout << fixed << setprecision(2);

    KomponenTetap sewa("T03", "Sewa Sound System", 2000000, 2150000);
    KomponenVariabel konsumsi("V01", "Konsumsi", 4000000, 4300000);

    cout << "--- Uji KomponenTetap ---" << endl;
    sewa.tampilDetail();
    cout << endl << "--- Uji KomponenVariabel ---" << endl;
    konsumsi.tampilDetail();

    cout << endl << "--- Uji ubah realisasi ---" << endl;
    if (konsumsi.setRealisasi(3800000)) {
        cout << "Realisasi diubah, status baru: " << konsumsi.getStatus() << endl;
    }
    if (!konsumsi.setRealisasi(-100)) {
        cout << "Realisasi negatif ditolak" << endl;
    }
    return 0;
}
