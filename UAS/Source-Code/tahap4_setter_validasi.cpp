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
