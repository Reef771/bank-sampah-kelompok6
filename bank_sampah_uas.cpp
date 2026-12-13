#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

const int MAX_NASABAH = 100;

const int JUMLAH_JENIS = 5;
const int MAX_RIWAYAT = 500;
const string FILE_NASABAH = "nasabah.txt";
const string FILE_RIWAYAT = "riwayat.txt";

const string JENIS_SAMPAH[JUMLAH_JENIS] = {"Plastik", "Kertas", "Logam", "Kaca", "Organik"};
const double HARGA_PER_KG[JUMLAH_JENIS] = {3000, 2000, 8000, 1500, 500};

const double BATAS_BERAT_BONUS = 10.0;
const double BATAS_SILVER = 50.0;
const double BATAS_GOLD = 100.0;
const double MIN_PENARIKAN = 5000;

struct Nasabah {
    string id;
    string nama;
    double saldo;
    double totalBerat;
    bool aktif;
};

struct Riwayat {
    int id;
    string idNasabah;
    string tipe;
    int jenis;
    double berat;
    double nilai;
    int hari;
};

Riwayat daftarRiwayat[MAX_RIWAYAT];
int jumlahRiwayat = 0;

Nasabah daftarNasabah[MAX_NASABAH];
int jumlahNasabah = 0;


void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(),  '\n');
}

int inputInt(string pesan, int minVal, int maxVal) {
    int nilai;
    while (true) {
        cout << pesan;
        cin >> nilai;
        if (cin.fail()) {
            cout << " [!] Input harus berupa angka bulat.\n";
            bersihkanInput();
        } else if (nilai < minVal || nilai > maxVal) {
            cout << " [!] Input harus antara " << minVal << " dan " << maxVal << ".\n";
            bersihkanInput();
        } else {
            bersihkanInput();
            return nilai;
        }
    }
}

double inputDouble(string pesan, double minVal,double maxVal) {
    double nilai;
    while (true) {
        cout << pesan;
        cin >> nilai;
        if (cin.fail()) {
            cout << " [!] Input harus berupa angka.\n";
            bersihkanInput();
        } else if (nilai < minVal || nilai > maxVal) {
                        stringstream pesanBatas;
            pesanBatas << fixed << setprecision(1);
            if (maxVal >= 1e12) {
                pesanBatas << "  [!] Input minimal " << minVal << ".\n";
            } else {
                pesanBatas << "  [!] Input harus antara " << minVal << " dan " << maxVal << ".\n";
            }
            cout << pesanBatas.str();
            bersihkanInput();
        } else {
            bersihkanInput();
            return nilai;
        }
    }
}

string inputTeks(string pesan) {
    string teks;
    while (true) {
        cout << pesan;
        getline(cin, teks);
        if (teks.empty()) {
            cout << " [!] Input tidak boleh kosong.\n";
        } else if (teks.find('|') !=string::npos) {
            cout << " [!] Input tidak boleh mengandung karakter '|'.\n";
        } else {
            return teks;
        }
    }
}

string hurufKecil(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks [i] = teks [i] + ('a' - 'A');
        }
    }
    return teks;
}

string hurufBesar(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] >= 'a' && teks [i] <= 'z') {
            teks [i] = teks[i] - ('a' - 'A');
        }
    }
    return teks;
}

double teksKeAngka(string teks) {
    double hasil = 0;
    stringstream ss(teks);
    ss >> hasil;
    return hasil;
}

void garis(int panjang) {
    cout << string(panjang, '-') << "\n";
}

int cariIndeksNasabah(Nasabah data[], int n, string id) {
    id = hurufBesar(id);
    for (int i = 0; i < n; i++) {
        if (data[i].id == id) {
            return i;
        }
    }
    return -1;
}

string levelNasabah(double totalBerat) {
    if (totalBerat >= BATAS_GOLD) {
        return "Gold";
    } else if (totalBerat >= BATAS_SILVER) {
        return "Silver";
    } else {
        return "Reguler";
    }
}

double hitungPersenBonus(double beratSetoran,double totalBeratSebelum) {
    double persen = 0;

    if (beratSetoran >= BATAS_BERAT_BONUS) {
        persen += 10;
    }

    if (totalBeratSebelum >= BATAS_GOLD) {
        persen += 5;
    } else if (totalBeratSebelum >= BATAS_SILVER) {
        persen += 2;
    } 

    return persen;
}

double hitungNilaiDasar(int jenis,double berat) {
    return berat * HARGA_PER_KG[jenis];
}

string buatIdBaru() {
    int nomorTerbesar = 0;
    for (int i= 0; i < jumlahNasabah; i++) {
        int nomor = (int)teksKeAngka(daftarNasabah[i].id.substr(1));
        if (nomor > nomorTerbesar) {
            nomorTerbesar = nomor;
        }
    }
    stringstream ss;
    ss << "N" << setw(3) << setfill('0') << (nomorTerbesar + 1);
    return ss.str();
}

int buatIdRiwayatBaru() {
    int idTerbesar = 0;
    for (int i = 0; i < jumlahRiwayat; i++) {
        if (daftarRiwayat[i].id > idTerbesar) {
            idTerbesar = daftarRiwayat[i].id;
        }
    }
    return idTerbesar + 1;
}

int bacaFileNasabah(Nasabah data[]) {
    ifstream file(FILE_NASABAH.c_str());
    if (!file.is_open()) {
        cout << " [!] File " << FILE_NASABAH << " Belum tersedia. Mulai dengan data kosong.\n";
        return 0;
    }

    int n = 0;
    string baris;
    while (getline(file, baris) && n < MAX_NASABAH) {
        if (baris.empty()) continue;

        stringstream ss(baris);
        string id, nama, saldo, berat, aktif;
        getline(ss, id, '|');
        getline(ss, nama, '|');
        getline(ss, saldo, '|');
        getline(ss, berat, '|');
        getline(ss, aktif, '|');

        data[n].id = id;
        data[n].nama = nama;
        data[n].saldo = teksKeAngka(saldo);
        data[n].totalBerat = teksKeAngka (berat);
        data[n].aktif = (aktif == "1");
        n++;
    }
    file.close();
    return n;

}

int bacaFileRiwayat(Riwayat data[]) {
    ifstream  file(FILE_RIWAYAT.c_str());
    if (!file.is_open()) {
        cout << " [!] File " << FILE_RIWAYAT <<" Belum tersedia. Mulai dengan riwayat kosong.\n";
        return 0;
    }
    
    int n = 0;
    string baris;
    while (getline(file, baris) && n < MAX_RIWAYAT) {
        if (baris.empty()) continue;

        stringstream ss (baris);
        string id, idNasabah, tipe, jenis, berat, nilai, hari;
        getline(ss, id, '|');
        getline(ss, idNasabah, '|');
        getline(ss, tipe, '|');
        getline(ss, jenis, '|');
        getline(ss, berat, '|');
        getline(ss, nilai, '|');
        getline(ss, hari, '|');

        data[n].id = (int)teksKeAngka(id);
        data[n].idNasabah = idNasabah;
        data[n].tipe = tipe;
        data[n].jenis = (int)teksKeAngka(jenis);
        data[n].berat = teksKeAngka(berat);
        data[n].nilai = teksKeAngka(nilai);
        data[n].hari = (int)teksKeAngka(hari);
        n++;

    }
    file.close();
    return n;
}

bool simpanSemuaData() {
    ofstream fNasabah(FILE_NASABAH.c_str());
    ofstream fRiwayat(FILE_RIWAYAT.c_str());
    if (!fNasabah.is_open() || !fRiwayat.is_open()) {
        cout << " [!] Gagal membuka file untuk disimpan.\n";
        return false;
    }

    fNasabah << fixed << setprecision(2);
    for (int i = 0; i < jumlahNasabah; i++) {
        fNasabah << daftarNasabah[i].id << "|"
                 << daftarNasabah[i].nama << "|"
                 << daftarNasabah[i].saldo << "|"
                 << daftarNasabah[i].totalBerat << "|"
                 << (daftarNasabah[i].aktif ? 1 : 0) << "\n";
    }

    fRiwayat << fixed << setprecision(2);
    for (int i = 0; i < jumlahRiwayat; i++) {
        fRiwayat << daftarRiwayat [i].id << "|"
                 << daftarRiwayat [i].idNasabah << "|"
                 << daftarRiwayat [i].tipe << "|"
                 << daftarRiwayat [i].jenis << "|"
                 << daftarRiwayat [i].berat << "|"
                 << daftarRiwayat [i].nilai << "|"
                 << daftarRiwayat [i].hari << "\n";
    }
    fNasabah.close();
    fRiwayat.close();
    return true;
}

void tampilHeaderNasabah() {
    cout << left << setw(4) << "No" << setw(7) << "ID" << setw(22) << "Nama"
         << right << setw(14) << "Saldo (Rp)" << setw(13) << "Berat (kg)"
         << "  " << left << setw(9) << "Level" << "Status\n";
    garis(78);
}

void tampilSatuNasabah(int nomor, Nasabah n) {
    cout << left << setw(4) << nomor << setw(7) << n.id << setw(22) << n.nama
         << right << fixed << setprecision(0) << setw(14) << n.saldo
         << setprecision(2) << setw(13) << n.totalBerat
         << "  " << left << setw(9) << levelNasabah(n.totalBerat)
         << (n.aktif ? "Aktif" : "Nonaktif") << "\n";
}

void tampilDaftarNasabah(Nasabah data[], int n) {
    if (n == 0) {
        cout << " Belum ada data nasabah.\n";
        return;
    }
    tampilHeaderNasabah();
    for (int i = 0; i < n; i++) {
        tampilSatuNasabah(i + 1, data[i]);
    }
}

void tambahNasabah() {
    if (jumlahNasabah >=  MAX_NASABAH) {
        cout << " [!] Kapasitas data nasabah penuh.\n";
        return;
    }
    Nasabah baru;
    baru.id = buatIdBaru();
    cout << " ID nasabah baru : " << baru.id << "\n";
    baru.nama = inputTeks(" Nama nasabah : ");
    baru.saldo = 0;
    baru.totalBerat = 0;
    baru.aktif = true;

    daftarNasabah[jumlahNasabah] = baru;
    jumlahNasabah++;
    simpanSemuaData();
    cout << " [OK] Nasabah " << baru.nama << " berhasil ditambahkan.\n";
    
}

void ubahNasabah() {
    string id = inputTeks("  Masukkan ID nasabah yang diubah: ");
    int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah, id);
    if (idx == -1) {
        cout << "  [!] ID nasabah tidak ditemukan.\n";
        return;
    }
    cout << "  Nama lama: " << daftarNasabah[idx].nama << "\n";
    daftarNasabah[idx].nama = inputTeks("  Nama baru: ");
    simpanSemuaData();
    cout << "  [OK] Data nasabah berhasil diubah.\n";
}

void ubahStatusNasabah() {
    string id = inputTeks("  Masukkan ID nasabah: ");
    int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah, id);
    if (idx == -1) {
        cout << "  [!] ID nasabah tidak ditemukan.\n";
        return;
    }
    Nasabah &n = daftarNasabah[idx];
    if (n.aktif) {
        if (n.saldo > 0) {
            cout << "  [!] Nasabah masih memiliki saldo Rp" << fixed << setprecision(0)
                 << n.saldo << ". Tarik saldo terlebih dahulu.\n";
            return;
        }
        n.aktif = false;
        cout << "  [OK] Nasabah " << n.nama << " dinonaktifkan.\n";
    } else {
        n.aktif = true;
        cout << "  [OK] Nasabah " << n.nama << " diaktifkan kembali.\n";
    }
    simpanSemuaData();
}

void menuDataNasabah() {
    int pilih;
    do {
        cout << "\n                                   \n";
        cout << "\n=== DATA NASABAH ===\n";
        cout << "1. Tampilkan Semua Nasabah\n";
        cout << "2. Tambah Nasabah\n";
        cout << "3. Ubah Nama Nasabah\n";
        cout << "4. Nonaktifkan / Aktifkan Nasabah\n";
        cout << "0. Kembali\n";
        cout << "\n                                   \n";
        pilih = inputInt("Pilih: ", 0, 4);

        switch (pilih) {
            case 1: tampilDaftarNasabah(daftarNasabah, jumlahNasabah); break;
            case 2: tambahNasabah(); break;
            case 3: ubahNasabah(); break;
            case 4: ubahStatusNasabah(); break;
        }
    } while (pilih !=0);
}

void tampilHeaderRiwayat() {
    cout << left << setw(5) << "ID" << setw(7) << "Hari" << setw(8) << "Nasabah"
         << setw(7) << "Tipe" << setw(10) << "Jenis"
         << right << setw(11) << "Berat(kg)" << setw(14) << "Nilai (Rp)" << "\n";
    garis(62);
}

void tampilSatuRiwayat(Riwayat r) {
    string namaJenis = (r.jenis >= 0 && r.jenis < JUMLAH_JENIS) ? JENIS_SAMPAH[r.jenis] : "-";
    cout << left << setw(5) << r.id << setw(7) << r.hari << setw(8) << r.idNasabah
         << setw(7) << r.tipe << setw(10) << namaJenis
         << right << fixed << setprecision(2) << setw(11) << r.berat
         << setprecision(0) << setw(14) << r.nilai << "\n";
}

void tampilDaftarHarga() {
    cout << "\n Daftar harga sampah per kg:\n";
    for (int i = 0; i < JUMLAH_JENIS; i++) {
        cout << "  " << (i + 1) << ". " << left << setw(10) << JENIS_SAMPAH[i] <<"Rp" << fixed << setprecision(0) << HARGA_PER_KG[i] << "\n";
    }
}

void prosesSetoran() {
    cout << "\n=== SETORAN SAMPAH ===\n";
    if  (jumlahRiwayat >= MAX_RIWAYAT) {
        cout << " [!] Kapasitas riwayat penuh.\n";
        return;
    }
    string id = inputTeks(" ID Nasabah : ");
    int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah, id);
    if (idx == -1) {
        cout << " [!] ID Nasabah tidak ditemukan.\n";
        return;
    }
    if (!daftarNasabah[idx].aktif) {
        cout << " [!] Nasabah nonaktif tidak dapat melakukan setoran.\n";
        return;
    }
    Nasabah &n = daftarNasabah[idx];
    cout << " Nasabah : " << n.nama << " (Level " << levelNasabah(n.totalBerat) << ")\n";

    tampilDaftarHarga();
    int jenis = inputInt (" Pilih jenis sampah (1-5): ", 1, JUMLAH_JENIS) - 1;
    double berat = inputDouble(" Berat sampah (kg, 0.1-500): ", 0.1,500);
    int hari = inputInt(" Hari ke- (1-9999): ", 1, 9999);

    double nilaiDasar = hitungNilaiDasar(jenis, berat);
    double persenBonus = hitungPersenBonus(berat, n.totalBerat);
    double bonus = nilaiDasar * persenBonus / 100.0;
    double totalNilai = nilaiDasar + bonus;

    n.saldo += totalNilai;
    
    n.totalBerat += berat;
    
    Riwayat r;
    r.id = buatIdRiwayatBaru();
    r.idNasabah = n.id;
    r.tipe = "SETOR";
    r.jenis = jenis;
    r.berat = berat;
    r.nilai = totalNilai;
    r.hari = hari;
    daftarRiwayat[jumlahRiwayat] = r;
    jumlahRiwayat++;


    simpanSemuaData();

    cout << fixed << setprecision(0);
    cout << "\n ----- BUKTI SETORAN -----\n";
    cout << " No. Riwayat : " << r.id << "\n";
    cout << " Jenis       : " << JENIS_SAMPAH[jenis] << " @Rp" << HARGA_PER_KG[jenis] << "/kg\n";
    cout << " Berat       : " << setprecision(2) << berat << " kg\n" << setprecision(0);
    cout << " Nilai dasar : Rp" << nilaiDasar << "\n";
    cout << " Bonus (" << persenBonus << "%) : Rp" << bonus << "\n";
    cout << " Total nilai : Rp" << totalNilai << "\n";
    cout << " Saldo baru  : Rp" << n.saldo << "\n";
    cout << " Level kini  : " << levelNasabah(n.totalBerat) << "\n";
    cout << " ---------------------------\n";
}

void prosesPenarikan() {
    cout << "\n=== PENARIKAN SALDO ===\n";
    if (jumlahRiwayat >= MAX_RIWAYAT) {
        cout << " [!] Kapasitas riwayat penuh.\n";
        return;
    }

    string id = inputTeks(" ID Nasabah: ");
    int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah, id);
    if (idx == -1) {
        cout << " [!] ID Nasabah tidak ditemukan.\n";
        return;
    }
    
    Nasabah &n = daftarNasabah[idx];
    if (!n.aktif) {
        cout << " [!] Nasabah nonaktif tidak dapat melakukan penarikan.\n";
        return;
    }

    cout << fixed << setprecision(0);
    cout << " Nasabah : " << n.nama << "\n";
    cout << " Saldo   : Rp" << n.saldo << "\n";

    if (n.saldo < MIN_PENARIKAN) {
        cout << " [!] Saldo kurang dari batas minimal penarikan (Rp" << MIN_PENARIKAN << ").\n";
        return;
    }

    double jumlah = inputDouble (" Jumlah penarikan (Rp): ", 0, 1e12);

    if (jumlah < MIN_PENARIKAN) {
        cout << " [!] Penarikan minimal Rp" << MIN_PENARIKAN << ".\n";
        return;
    }
    if (jumlah > n.saldo) {
        cout << " [!] Saldo tidak cukup. Penarikan dibatalkan.\n";
        return;
    }
    
    int hari = inputInt( " Hari ke- (1-9999): ", 1, 9999);

    n.saldo -= jumlah;
    Riwayat r;
    r.id = buatIdRiwayatBaru();
    r.idNasabah = n.id;
    r.tipe = "TARIK";
    r.jenis = -1;
    r.berat = 0;
    r.nilai = jumlah;
    r.hari = hari;
    daftarRiwayat[jumlahRiwayat] = r;
    jumlahRiwayat++;

    simpanSemuaData();
    cout << " [OK] penarikan Rp" << jumlah << " Berhasil. Sisa saldo: Rp" << n.saldo << "\n";
}

void cariBerdasarkanId() {
    string id = inputTeks(" Masukkan ID: ");
    int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah, id);
    if (idx == -1) {
        cout << " [!] Nasabah dengan ID " << hurufBesar(id) << " tidak ditemukan.\n";
        return;
    }
    
    tampilHeaderNasabah();
    tampilSatuNasabah(1, daftarNasabah[idx]);
}

void cariBerdasarkanNama() {
    string kunci = hurufKecil(inputTeks(" Kata kunci nama: "));
    int ditemukan = 0;
    for (int i = 0; i < jumlahNasabah; i++) {
        if (hurufKecil(daftarNasabah[i].nama).find(kunci) != string::npos) {
            if (ditemukan == 0) tampilHeaderNasabah();
            ditemukan++;
            tampilSatuNasabah(ditemukan, daftarNasabah[i]);
        }
    }
    if (ditemukan == 0) cout << " [!] Tidak ada nasabah yang cocok.\n";
}

void filterBerdasarkanLevel() {
    cout << " 1.Reguler 2.Silver 3.Gold\n";
    int p = inputInt(" Pilih level: ", 1, 3);
    string level = (p == 1) ? "Reguler" : (p == 2) ? "Silver" : "Gold";

    int ditemukan = 0;
    for (int i = 0; i < jumlahNasabah; i++) {
        if (levelNasabah(daftarNasabah[i].totalBerat) == level) {
            if (ditemukan == 0)tampilHeaderNasabah();
            ditemukan++;
            tampilSatuNasabah(ditemukan, daftarNasabah[i]);
        }
    }
    if (ditemukan == 0) cout << " Tidak ada nasabah dengan level " << level << ".\n";
}

void filterBerdasarkanSaldo() {
    double minSaldo = inputDouble(" Saldo Minimum (Rp): ", 0, 1e12);
    double maxSaldo = inputDouble(" Saldo Maksimum (Rp): ", minSaldo, 1e12);
    int ditemukan = 0;
    for (int i = 0; i < jumlahNasabah; i++) {
        if (daftarNasabah[i].saldo >= minSaldo && daftarNasabah[i].saldo <= maxSaldo) {
            if (ditemukan == 0) tampilHeaderNasabah();
            ditemukan++;
            tampilSatuNasabah(ditemukan, daftarNasabah[i]);
        }
    }
    if (ditemukan == 0) cout << " Tidak ada nasabah pada rentang saldo tersebut.\n";

}

void filterRiwayatJenis() {
    tampilDaftarHarga();
    int jenis = inputInt(" Pilih jenis sampah (1-5): ", 1, JUMLAH_JENIS) - 1;
    int ditemukan = 0;
    double totalBerat = 0;
    for (int i = 0; i < jumlahRiwayat; i++) {
        if (daftarRiwayat[i].tipe == "SETOR" && daftarRiwayat[i].jenis == jenis) {
            if (ditemukan == 0) tampilHeaderRiwayat();
            ditemukan++;
            totalBerat += daftarRiwayat[i].berat;
            tampilSatuRiwayat(daftarRiwayat[i]);
        }
    }
    if (ditemukan == 0) {
        cout << " Belum ada setoran " << JENIS_SAMPAH[jenis] << ".\n";
    } else {
        cout << " Total " << ditemukan << " setoran, " << fixed << setprecision(2) << totalBerat << " kg.\n";
    }
}

void menuCariFilter() {
    int pilih;
    do {
        cout << "\n=== CARI/FILTER ===\n";
        cout << "1. Cari Nasabah Berdasarkan ID\n";
        cout << "2. Cari Nasabah Berdasarkan Nama\n";
        cout << "3. Filter Nasabah Berdasarkan Level\n";
        cout << "4. Filter Nasabah Berdasarkan Rentang Saldo\n";
        cout << "5. Filter Riwayat Setoran Berdasarkan Jenis Sampah\n";
        cout << "0. Kembali\n";
        pilih = inputInt("Pilih: ", 0, 5);

        switch (pilih) {
            case 1: cariBerdasarkanId(); break;
            case 2: cariBerdasarkanNama(); break;
            case 3: filterBerdasarkanLevel(); break;
            case 4: filterBerdasarkanSaldo(); break;
            case 5: filterRiwayatJenis(); break;
        }
    } while (pilih !=0);
}

void urutkanNasabah(Nasabah data[], int n, int kriteria, bool menurun) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            double a = (kriteria == 1) ? data[j].saldo : data[j].totalBerat;
            double b = (kriteria == 1) ? data[j + 1].saldo : data[j + 1].totalBerat;

            bool tukar = menurun ? (a < b) : (a > b);
            if (tukar) {
                Nasabah temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void tampilPeringkat() {
    if (jumlahNasabah == 0) {
        cout << " Belum ada data nasabah.\n";
        return;
    }
    cout << " Urutkan berdasarkan: 1. saldo 2. Total Berat\n";
    int kriteria = inputInt(" Pilih: ", 1, 2);
    cout << " Urutkan: 1. Terbesar ke terkecil 2. Terkecil ke terbesar\n";
    int urutan = inputInt(" Pilih: ", 1, 2);

    Nasabah salinan[MAX_NASABAH];
    for (int i = 0; i < jumlahNasabah; i++) {
        salinan[i] = daftarNasabah[i];
    }
    urutkanNasabah(salinan, jumlahNasabah, kriteria, urutan == 1);

    cout << "\n PERINGKAT NASABAH BERDASARKAN " << (kriteria == 1 ? "SALDO" : "TOTAL BERAT") << "\n";
    tampilDaftarNasabah(salinan, jumlahNasabah);
}

void hitungBeratPerJenis(Riwayat data[], int n, double hasil[]) {
    for (int j = 0; j < JUMLAH_JENIS; j++) {
        hasil[j] = 0;
    }
    for (int i = 0; i < n; i++) {
        if (data[i].tipe == "SETOR" && data[i].jenis >= 0 && data[i].jenis < JUMLAH_JENIS) {
            hasil[data[i].jenis] += data[i].berat;
        }
    }
}

void tampilStatistik() {
    cout << "\n=== LAPORAN STATISTIK BANK SAMPAH ===\n";

    int jumlahAktif = 0;
    double totalSaldo = 0, totalBerat = 0;
    int idxSaldoMax = -1;
    for (int i = 0; i < jumlahNasabah; i++) {
        totalSaldo += daftarNasabah[i].saldo;
        totalBerat += daftarNasabah[i].totalBerat;
        if (daftarNasabah[i].aktif) jumlahAktif++;
        if (idxSaldoMax == -1 || daftarNasabah[i].saldo > daftarNasabah[idxSaldoMax].saldo) {
            idxSaldoMax = i;
        }
    }

    cout << fixed << setprecision(0);
    cout << "  Jumlah nasabah           : " << jumlahNasabah << " (" << jumlahAktif << " aktif)\n";
    cout << "  Total saldo nasabah      : Rp" << totalSaldo << "\n";
    if (jumlahNasabah > 0) {
        cout << "  Rata-rata saldo          : Rp" << totalSaldo / jumlahNasabah << "\n";
        cout << "  Saldo terbesar           : " << daftarNasabah[idxSaldoMax].nama
             << " (Rp" << daftarNasabah[idxSaldoMax].saldo << ")\n";
    }
    cout << setprecision(2);
    cout << "  Total sampah terkumpul   : " << totalBerat << " kg\n";

    int jumlahSetor = 0, jumlahTarik = 0;
    double totalNilaiSetor = 0, totalTarik = 0;
    for (int i = 0; i < jumlahRiwayat; i++) {
        if (daftarRiwayat[i].tipe == "SETOR") {
            jumlahSetor++;
            totalNilaiSetor += daftarRiwayat[i].nilai;
        } else {
            jumlahTarik++;
            totalTarik += daftarRiwayat[i].nilai;
        }
    }
    cout << setprecision(0);
    cout << "  Jumlah setoran           : " << jumlahSetor << " kali (Rp" << totalNilaiSetor << ")\n";
    cout << "  Jumlah penarikan         : " << jumlahTarik << " kali (Rp" << totalTarik << ")\n";

    double beratJenis[JUMLAH_JENIS];
    hitungBeratPerJenis(daftarRiwayat, jumlahRiwayat, beratJenis);

    int idxTerbanyak = 0;
    cout << "\n  Total berat per jenis sampah:\n";
    for (int j = 0; j < JUMLAH_JENIS; j++) {
        cout << "   - " << left << setw(10) << JENIS_SAMPAH[j] << right << fixed
             << setprecision(2) << setw(10) << beratJenis[j] << " kg\n";
        if (beratJenis[j] > beratJenis[idxTerbanyak]) {
            idxTerbanyak = j;
        }
    }
    if (beratJenis[idxTerbanyak] > 0) {
        cout << "  Jenis sampah terbanyak   : " << JENIS_SAMPAH[idxTerbanyak]
             << " (" << beratJenis[idxTerbanyak] << " kg)\n";
    }
}

void menuLaporan() {
    int pilih;
    do {
        cout << "\n=== PERINGKAT / LAPORAN ===\n";
        cout << "1. Peringkat Nasabah (Urutkan)\n";
        cout << "2. Statistik dan Jenis Sampah Terbanyak\n";
        cout << "0. Kembali\n";
        pilih = inputInt("Pilih: ", 0, 2);

        switch (pilih) {
            case 1: tampilPeringkat(); break;
            case 2: tampilStatistik(); break;
        }
    } while (pilih != 0);
}

void tampilRiwayat() {
    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    cout << "1. Semua Riwayat\n";
    cout << "2. Riwayat per Nasabah\n";
    int pilih = inputInt("Pilih: ", 1, 2);

    string id = "";
    if (pilih == 2) {
        id = inputTeks(" ID Nasabah: ");
        int idx = cariIndeksNasabah(daftarNasabah, jumlahNasabah,id);
        if (idx == -1) {
            cout << " [!] ID Nasabah tidak ditemukan.\n";
            return;
        }
        id = daftarNasabah[idx].id;
        cout << " Riwayat " << daftarNasabah[idx].nama << ":\n";
    }

    int ditampilkan = 0;
    for (int i = 0; i < jumlahRiwayat; i++) {
        if (pilih == 1 || daftarRiwayat[i].idNasabah == id) {
            if (ditampilkan == 0) tampilHeaderRiwayat();
            tampilSatuRiwayat(daftarRiwayat[i]);
            ditampilkan++;
        }
    }
    if (ditampilkan == 0) cout << " Belum ada riwayat transaksi.\n";
}

void menuSimpanBaca() {
    cout << "\n=== SIMPAN / BACA DATA ===\n";
    cout << "1. Simpan data ke file\n";
    cout << "2. Muat ulang data dari file\n";
    cout << "0. Kembali\n";
    int pilih = inputInt("Pilih: ", 0, 2);

    if (pilih == 1) {
        if (simpanSemuaData()) {
            cout << " [OK] " << jumlahNasabah << " nasabah dan " << jumlahRiwayat
                 << " riwayat disimpan ke " << FILE_NASABAH << " dan " << FILE_RIWAYAT << ".\n";
        }
    } else if (pilih == 2) {
        jumlahNasabah = bacaFileNasabah(daftarNasabah);
        jumlahRiwayat = bacaFileRiwayat(daftarRiwayat);
        cout << " [OK] " << jumlahNasabah << " nasabah dan " << jumlahRiwayat
             << " riwayat dibaca dari file.\n";
    }
}


void tampilMenuUtama() {
    cout << "\n==============================================\n";
    cout << "         SISTEM MANAJEMEN BANK SAMPAH\n";
    cout << "==============================================\n";
    cout << "1. Data Nasabah\n";
    cout << "2. Setoran Sampah\n";
    cout << "3. Penarikan Saldo\n";
    cout << "4. Cari / Filter\n";
    cout << "5. Peringkat / Laporan\n";
    cout << "6. Riwayat Transaksi\n";
    cout << "7. Simpan / Baca Data\n";
    cout << "0. Keluar\n";
}

int main() {
    jumlahNasabah = bacaFileNasabah(daftarNasabah);
    jumlahRiwayat = bacaFileRiwayat(daftarRiwayat);
    cout << "Data dimuat: " << jumlahNasabah << " nasabah, " << jumlahRiwayat << " riwayat.\n";

    int pilihan;
    do {
        tampilMenuUtama();
        pilihan = inputInt("Pilih menu (0-7): ", 0, 7);
        
        switch (pilihan) {
            case 1: menuDataNasabah();break;
            case 2: prosesSetoran();break;
            case 3: prosesPenarikan();break;
            case 4: menuCariFilter();break;
            case 5: menuLaporan();break;
            case 6: tampilRiwayat();break;
            case 7: menuSimpanBaca();break;
            case 0: simpanSemuaData();
            cout << " Data tersimpan. Terima kasih telah menggunakan Bank Sampah!\n";
            break;
        }
    } while (pilihan !=0);
    return 0;
}