#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Sensor {
protected:
    string idSensor;
    string lokasi;
    double data;
    double Kalibrasi;

public:
    Sensor(string id, string loc)
        : idSensor(id), lokasi(loc), data(0.0), Kalibrasi(0.0) {}

    virtual ~Sensor() = default;

    virtual double bacaData() = 0;
    virtual void kalibrasi(double offset) = 0;
    virtual string getSatuan() const = 0;

    string getIdSensor() const { return idSensor; }
    string getLokasi() const { return lokasi; }
};

class SensorSuhu : public Sensor {
private:
    int langkah;

public:
    SensorSuhu(string id, string loc)
        : Sensor(id, loc), langkah(0) {}

    double bacaData() override {
        double pola[] = {33.5, 34.0, 29.5, 31.0, 33.8, 24.5};
        data = pola[langkah % 6];
        langkah++;
        return data + Kalibrasi;
    }

    void kalibrasi(double offset) override {
        if (offset >= -5.0 && offset <= 5.0) {
            Kalibrasi = offset;
            cout << "[SUKSES] Kalibrasi Suhu berhasil diset ke offset: " << offset << " " << getSatuan() << "\n";
        } else {
            cout << "[GAGAL] Offset kalibrasi Suhu di luar batas aman (-5.0 s.d 5.0)!\n";
        }
    }

    string getSatuan() const override {
        return "°C";
    }
};

class SensorKelembaban : public Sensor {
private:
    int langkah;

public:
    SensorKelembaban(string id, string loc)
        : Sensor(id, loc), langkah(0) {}

    double bacaData() override {
        double pola[] = {86.0, 88.5, 76.0, 79.0, 37.5, 89.0};
        data = pola[langkah % 6];
        langkah++;
        return data + Kalibrasi;
    }

    void kalibrasi(double offset) override {
        if (offset >= -10.0 && offset <= 10.0) {
            Kalibrasi = offset;
            cout << "[SUKSES] Kalibrasi Kelembaban berhasil diset ke offset: " << offset << " " << getSatuan() << "\n";
        } else {
            cout << "[GAGAL] Offset kalibrasi Kelembaban di luar batas aman (-10.0 s.d 10.0)!\n";
        }
    }

    string getSatuan() const override {
        return "%";
    }
};

class SensorTekanan : public Sensor {
private:
    int langkah;

public:
    SensorTekanan(string id, string loc)
        : Sensor(id, loc), langkah(0) {}

    double bacaData() override {
        double pola[] = {1001.2, 998.5, 1013.25, 1012.0, 1012.5, 1002.0};
        data = pola[langkah % 6];
        langkah++;
        return data + Kalibrasi;
    }

    void kalibrasi(double offset) override {
        if (offset >= -20.0 && offset <= 20.0) {
            Kalibrasi = offset;
            cout << "[SUKSES] Kalibrasi Tekanan udara berhasil diset ke offset: " << offset << " " << getSatuan() << "\n";
        } else {
            cout << "[GAGAL] Offset kalibrasi Tekanan di luar batas aman (-20.0 s.d 20.0)!\n";
        }
    }

    string getSatuan() const override {
        return "hPa";
    }
};

class SistemPeringatanDini {
private:
    vector<string> daftarPeringatan;

public:
    void resetPeringatan() {
        daftarPeringatan.clear();
    }

    void evaluasiSensor(Sensor* s, double nilai) {
        if (s == nullptr) return;

        if (dynamic_cast<SensorSuhu*>(s) != nullptr) {
            if (nilai > 32.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Suhu terlalu tinggi (" + to_string(nilai) + " °C)");
            } else if (nilai < 18.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Suhu terlalu rendah (" + to_string(nilai) + " °C)");
            }
        } else if (dynamic_cast<SensorKelembaban*>(s) != nullptr) {
            if (nilai > 82.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Kelembaban terlalu tinggi (" + to_string(nilai) + " %)");
            } else if (nilai < 40.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Kelembaban terlalu rendah (" + to_string(nilai) + " %)");
            }
        } else if (dynamic_cast<SensorTekanan*>(s) != nullptr) {
            if (nilai < 1005.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Tekanan udara turun drastis (" + to_string(nilai) + " hPa)");
            } else if (nilai > 1020.0) {
                daftarPeringatan.push_back("[" + s->getIdSensor() + "] Tekanan udara tinggi (" + to_string(nilai) + " hPa)");
            }
        }
    }

    void kirimPeringatan() const {
        if (daftarPeringatan.empty()) return;

        cout << "\n========================================\n";
        cout << " [!] PERINGATAN DINI BAHAYA CUACA BURUK!\n";
        for (const string& item : daftarPeringatan) {
            cout << " - " << item << "\n";
        }
        cout << "========================================\n\n";
    }
};

class UnitCatuDaya {
public:
    UnitCatuDaya() { cout << "-> Unit Catu Daya diaktifkan.\n"; }
    ~UnitCatuDaya() { cout << "-> Unit Catu Daya dimatikan.\n"; }
    void statusPower() const { cout << "Catu Daya: Stabil (100% - Solar Panel Active)\n"; }
};

class BufferMemoriLokal {
public:
    BufferMemoriLokal() { cout << "-> BufferMemoriLokal dialokasikan.\n"; }
    ~BufferMemoriLokal() { cout << "-> BufferMemoriLokal dibersihkan.\n"; }
    void simpanLog(const string& data) const { cout << "[LOG BUFFER]: " << data << "\n"; }
};

class StasiunCuaca {
private:
    string namaStasiun;
    UnitCatuDaya* catuDaya;
    BufferMemoriLokal* memoriLokal;
    vector<Sensor*> daftarSensor;
    vector<Sensor*> sensorTerlepas;

public:
    StasiunCuaca(string nama) : namaStasiun(nama) {
        cout << "Memulai Inisialisasi Stasiun Cuaca: " << namaStasiun << "\n";
        catuDaya = new UnitCatuDaya();
        memoriLokal = new BufferMemoriLokal();
    }

    ~StasiunCuaca() {
        cout << "\nMenghancurkan Stasiun Cuaca: " << namaStasiun << "\n";
        delete catuDaya;
        delete memoriLokal;
        cout << "Stasiun Cuaca berhasil dibersihkan.\n";
    }

    void attachSensor(Sensor* s) {
        if (s == nullptr) return;
        daftarSensor.push_back(s);
        cout << "[INFO] Sensor " << s->getIdSensor() << " berhasil dipasang ke stasiun.\n";
    }

    void detachSensor(const string& id) {
        for (auto it = daftarSensor.begin(); it != daftarSensor.end(); ++it) {
            if ((*it)->getIdSensor() == id) {
                cout << "[INFO] Sensor " << id << " dicopot dari stasiun.\n";
                sensorTerlepas.push_back(*it);
                daftarSensor.erase(it);
                return;
            }
        }
        cout << "[WARNING] Sensor dengan ID " << id << " tidak ditemukan di daftar aktif.\n";
    }

    void reattachSensor(const string& id) {
        for (auto it = sensorTerlepas.begin(); it != sensorTerlepas.end(); ++it) {
            if ((*it)->getIdSensor() == id) {
                daftarSensor.push_back(*it);
                sensorTerlepas.erase(it);
                cout << "[INFO] Sensor " << id << " berhasil dipasang kembali ke stasiun.\n";
                return;
            }
        }
        cout << "[WARNING] Sensor dengan ID " << id << " tidak ditemukan di daftar sensor terlepas.\n";
    }

    void tampilkanSensorTerlepas() const {
        cout << "\nDaftar Sensor Terlepas (Bisa Dipasang Kembali):\n";
        if (sensorTerlepas.empty()) {
            cout << "Tidak ada sensor yang sedang dicopot.\n";
            return;
        }
        for (size_t i = 0; i < sensorTerlepas.size(); ++i) {
            cout << (i + 1) << ". ID: " << sensorTerlepas[i]->getIdSensor()
                 << " | Lokasi: " << sensorTerlepas[i]->getLokasi()
                 << " | Satuan: " << sensorTerlepas[i]->getSatuan() << "\n";
        }
    }

    void pindaiData(SistemPeringatanDini& alertSystem) {
        cout << "\n--- Memulai Pemindaian Berkala (" << namaStasiun << ") ---\n";
        catuDaya->statusPower();
        alertSystem.resetPeringatan();

        if (daftarSensor.empty()) {
            cout << "Tidak ada sensor yang terpasang!\n";
            return;
        }

        for (Sensor* s : daftarSensor) {
            double nilai = s->bacaData();
            cout << "Sensor [" << s->getIdSensor() << "] (" << s->getLokasi() << "): "
                 << nilai << " " << s->getSatuan() << "\n";

            memoriLokal->simpanLog(s->getIdSensor() + " tercatat " + to_string(nilai) + " " + s->getSatuan());
            alertSystem.evaluasiSensor(s, nilai);
        }

        alertSystem.kirimPeringatan();
    }

    void tampilkanDaftarSensor() const {
        cout << "\nDaftar Sensor Aktif di " << namaStasiun << ":\n";
        if (daftarSensor.empty()) {
            cout << "Belum ada sensor aktif.\n";
            return;
        }
        for (size_t i = 0; i < daftarSensor.size(); ++i) {
            cout << (i + 1) << ". ID: " << daftarSensor[i]->getIdSensor()
                 << " | Lokasi: " << daftarSensor[i]->getLokasi()
                 << " | Satuan: " << daftarSensor[i]->getSatuan() << "\n";
        }
    }

    Sensor* getSensorById(const string& id) const {
        for (Sensor* s : daftarSensor) {
            if (s->getIdSensor() == id) return s;
        }
        return nullptr;
    }
};

int main() {
    SistemPeringatanDini alertSystem;
    StasiunCuaca* stasiunPusat = new StasiunCuaca("AWS-Purbalingga-01");

    Sensor* s1 = new SensorSuhu("Q001", "Atap Gedung A");
    Sensor* s2 = new SensorKelembaban("W001", "Taman Meteorologi");
    Sensor* s3 = new SensorTekanan("E001", "Ruang Kontrol");

    stasiunPusat->attachSensor(s1);
    stasiunPusat->attachSensor(s2);
    stasiunPusat->attachSensor(s3);

    int pilihan = 0;
    do {
        cout << "\n========================================\n";
        cout << "   CONSOLE CLI - STASIUN CUACA IOT      \n";
        cout << "========================================\n";
        cout << "1. Pindai Data Berkala\n";
        cout << "2. Tampilkan Daftar Sensor\n";
        cout << "3. Kalibrasi Sensor\n";
        cout << "4. Copot Sensor\n";
        cout << "5. Pasang Kembali Sensor\n";
        cout << "6. Keluar\n";
        cout << "Pilihan Anda: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                stasiunPusat->pindaiData(alertSystem);
                break;
            case 2:
                stasiunPusat->tampilkanDaftarSensor();
                break;
            case 3: {
                string id;
                double offset;
                cout << "Masukkan ID Sensor yang akan dikalibrasi: ";
                cin >> id;
                Sensor* target = stasiunPusat->getSensorById(id);
                if (target != nullptr) {
                    cout << "Masukkan nilai offset: ";
                    cin >> offset;
                    target->kalibrasi(offset);
                } else {
                    cout << "Sensor tidak ditemukan!\n";
                }
                break;
            }
            case 4: {
                string id;
                cout << "Masukkan ID Sensor yang ingin dicopot: ";
                cin >> id;
                stasiunPusat->detachSensor(id);
                break;
            }
            case 5: {
                stasiunPusat->tampilkanSensorTerlepas();
                string id;
                cout << "Masukkan ID Sensor yang ingin dipasang kembali: ";
                cin >> id;
                stasiunPusat->reattachSensor(id);
                break;
            }
            case 6:
                cout << "Keluar dari program...\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 6);

    delete stasiunPusat;
    delete s1;
    delete s2;
    delete s3;

    return 0;
}