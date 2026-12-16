// =====================================================================
// TUGAS BESAR ANALISIS KOMPLEKSITAS ALGORITMA
// Binary Search Iteratif vs Rekursif - Students Performance in Exams
// Data diurutkan berdasarkan NILAI AKHIR (rata-rata math, reading, writing)
// Kompilasi : g++ main_menu.cpp -o main
// Grafik    : python generate_graph.py   (file terpisah, membaca CSV hasil)
// =====================================================================
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>   // sort
#include <fstream>     // baca dataset & simpan hasil
#include <chrono>      // ukur waktu
using namespace std;
using namespace std::chrono;

const int MAKS_N     = 1000000;               // ukuran input maksimum
const int REPETISI   = 50000;                 // satu pencarian terlalu cepat -> diulang
const int PUTARAN    = 3;                      // ukur 3 kali, ambil yang tercepat
const string FILE_HASIL = "hasil_running_time.csv";

struct Siswa {
    int id;
    int mat;
    int baca;
    int tulis;
    int nilai;                                // nilai akhir = pembulatan rata-rata 3 skor
};

struct Hasil {
    int kasus;                                // 1 = terbaik, 2 = rata-rata, 3 = terburuk
    int n;
    double iter;                              // nanodetik per pencarian
    double rek;
};

vector<Siswa> dasar;                          // isi dataset CSV (kalau ada)
vector<Siswa> dataUrut;                       // data yang sudah terurut naik
vector<Hasil> hasil;                          // hasil pengujian (tabel)
int ukuranInput = 1000;

int penahan = 0;                              // menyimpan hasil pencarian agar tidak dianggap tidak terpakai
int targetUji = 0;                            // nilai yang sedang dicari saat pengukuran

// ---------------------------------------------------------------------
// ALGORITMA: BINARY SEARCH (mengembalikan indeks, atau -1 jika tidak ada)
// ---------------------------------------------------------------------
int cariIteratif(const vector<Siswa>& a, int target) {
    int kiri = 0, kanan = (int)a.size() - 1;
    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (a[tengah].nilai == target) return tengah;
        else if (a[tengah].nilai < target) kiri = tengah + 1;
        else kanan = tengah - 1;
    }
    return -1;
}

int cariRekursif(const vector<Siswa>& a, int kiri, int kanan, int target) {
    if (kiri > kanan) return -1;                        // basis: tidak ditemukan
    int tengah = kiri + (kanan - kiri) / 2;
    if (a[tengah].nilai == target) return tengah;       // basis: ketemu
    else if (a[tengah].nilai < target) return cariRekursif(a, tengah + 1, kanan, target);
    else return cariRekursif(a, kiri, tengah - 1, target);
}

// ---------------------------------------------------------------------
// DATA
// ---------------------------------------------------------------------
// Baca StudentsPerformance.csv: 3 kolom terakhir = math, reading, writing
void muatDataset() {
    ifstream file("StudentsPerformance.csv");
    string baris;
    getline(file, baris);                               // lewati header
    while (getline(file, baris)) {
        // Hapus semua tanda kutip (") dan carriage return (\r) di baris ini
        baris.erase(remove(baris.begin(), baris.end(), '"'), baris.end());
        baris.erase(remove(baris.begin(), baris.end(), '\r'), baris.end());

        size_t p3 = baris.rfind(',');
        if (p3 == string::npos || p3 == 0) continue;
        size_t p2 = baris.rfind(',', p3 - 1);
        if (p2 == string::npos || p2 == 0) continue;
        size_t p1 = baris.rfind(',', p2 - 1);
        if (p1 == string::npos) continue;

        Siswa s;
        s.mat   = stoi(baris.substr(p1 + 1, p2 - p1 - 1));
        s.baca  = stoi(baris.substr(p2 + 1, p3 - p2 - 1));
        s.tulis = stoi(baris.substr(p3 + 1));
        s.nilai = (s.mat + s.baca + s.tulis + 1) / 3;   // dibulatkan
        s.id = 0;
        dasar.push_back(s);
    }
}

bool lebihKecil(const Siswa& a, const Siswa& b) {       // pembanding untuk sort
    return a.nilai < b.nilai;
}

// Isi data sebanyak n (dari dataset, diulang jika n lebih besar) lalu urutkan
void buatData(int n) {
    dataUrut.clear();
    dataUrut.reserve(n);
    for (int i = 0; i < n; i++) {
        Siswa s = dasar[i % dasar.size()];
        s.id = i + 1;
        dataUrut.push_back(s);
    }
    sort(dataUrut.begin(), dataUrut.end(), lebihKecil);
    ukuranInput = n;
}

// ---------------------------------------------------------------------
// UKUR WAKTU
// algo: 1 = iteratif, 2 = rekursif. Hasil = nanodetik per pencarian.
// rataRata = true -> nilai yang dicari bergantian 0..100 (kasus rata-rata)
// ---------------------------------------------------------------------
double ukurWaktu(int algo, int target, bool rataRata) {
    double terbaik = -1;
    for (int p = 0; p < PUTARAN; p++) {
        targetUji = rataRata ? 0 : target;
        int jumlah = 0;
        steady_clock::time_point mulai = steady_clock::now();
        for (int i = 0; i < REPETISI; i++) {
            if (rataRata) {
                int x = targetUji + 1;
                if (x > 100) x = 0;
                targetUji = x;
            }
            int t = targetUji;
            if (algo == 1) jumlah += cariIteratif(dataUrut, t);
            else           jumlah += cariRekursif(dataUrut, 0, (int)dataUrut.size() - 1, t);
        }
        steady_clock::time_point selesai = steady_clock::now();
        penahan = jumlah;
        double ns = (double)duration_cast<nanoseconds>(selesai - mulai).count() / REPETISI;
        if (terbaik < 0 || ns < terbaik) terbaik = ns;
    }
    return terbaik;
}

// ---------------------------------------------------------------------
// FILE HASIL (CSV, ditambah terus - tidak menimpa hasil lama)
// Tabel di aplikasi hanya berisi hasil sesi ini; CSV berisi semua hasil.
// ---------------------------------------------------------------------
void siapkanFile() {
    ifstream cek(FILE_HASIL.c_str());
    bool kosong = !cek || cek.peek() == EOF;
    cek.close();
    if (kosong) {
        ofstream f(FILE_HASIL.c_str());
        f << "kasus,n,iteratif_ns,rekursif_ns" << endl;
    }
}

void catatHasil(int kasus, int n, double it, double rk) {
    Hasil h = {kasus, n, it, rk};
    hasil.push_back(h);
    ofstream f(FILE_HASIL.c_str(), ios::app);
    f << kasus << "," << n << "," << it << "," << rk << endl;
}

string namaKasus(int k) {
    if (k == 1) return "Terbaik";
    if (k == 2) return "Rata-rata";
    return "Terburuk";
}

// ---------------------------------------------------------------------
// INPUT
// ---------------------------------------------------------------------
int bacaAngka(const string& pesan, int bawah, int atas) {
    int x;
    while (true) {
        cout << pesan;
        if (cin >> x && x >= bawah && x <= atas) return x;
        if (cin.eof()) return bawah;                 // input habis (Ctrl+D)
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Input tidak valid (" << bawah << " - " << atas << ")." << endl;
    }
}

// ---------------------------------------------------------------------
// MENU 1: ATUR INPUT SIZE
// ---------------------------------------------------------------------
void menuAturInput() {
    int n = bacaAngka("\n  Masukkan ukuran input n (1 - 1000000): ", 1, MAKS_N);
    buatData(n);
    cout << "  " << n << " data siswa dibuat dan diurutkan menurut nilai akhir." << endl;
}

// ---------------------------------------------------------------------
// MENU 2: PENCARIAN DATA (+ langsung hitung running time)
// ---------------------------------------------------------------------
void menuPencarian() {
    cout << "\n  Pilih algoritma:  1. Iteratif   2. Rekursif" << endl;
    int algo = bacaAngka("  Pilihan (1/2): ", 1, 2);
    cout << "  Contoh nilai: 70 (mungkin ada), 101 (pasti tidak ada)." << endl;
    int target = bacaAngka("  Nilai akhir yang dicari: ", -1000, 1000);

    int idx;
    if (algo == 1) idx = cariIteratif(dataUrut, target);
    else           idx = cariRekursif(dataUrut, 0, (int)dataUrut.size() - 1, target);
    double ns = ukurWaktu(algo, target, false);

    cout << "\n  Algoritma : " << (algo == 1 ? "Binary Search Iteratif" : "Binary Search Rekursif") << endl;
    cout << "  Input (n) : " << ukuranInput << endl;
    if (idx == -1) {
        cout << "  Hasil     : nilai akhir " << target << " TIDAK ditemukan." << endl;
    } else {
        const Siswa& s = dataUrut[idx];
        cout << "  Hasil     : ditemukan di indeks " << idx << endl;
        cout << "  Siswa     : ID " << s.id << ", math " << s.mat << ", reading " << s.baca
             << ", writing " << s.tulis << ", nilai akhir " << s.nilai << endl;
    }
    cout << "  Running time : " << ns << " ns" << endl;
}

// ---------------------------------------------------------------------
// MENU 3: UJI RUNNING TIME (terbaik / rata-rata / terburuk)
// ---------------------------------------------------------------------
void ujiKasus(int kasus) {
    int target = 0;
    bool rata = false;
    if (kasus == 1) target = dataUrut[(ukuranInput - 1) / 2].nilai;   // tepat di tengah
    else if (kasus == 2) rata = true;                                 // nilai 0..100 bergantian
    else target = 101;                                                // tidak pernah ada

    double it = ukurWaktu(1, target, rata);
    double rk = ukurWaktu(2, target, rata);
    catatHasil(kasus, ukuranInput, it, rk);

    cout << "  ";
    cout.width(10);  cout << namaKasus(kasus);
    cout << " | Iteratif ";
    cout.width(8);   cout << it;
    cout << " ns | Rekursif ";
    cout.width(8);   cout << rk;
    cout << " ns" << endl;
}

void menuUjiRunningTime() {
    cout << "\n  Uji running time untuk n = " << ukuranInput << endl;
    cout << "    1. Terbaik   (nilai tepat di tengah data)" << endl;
    cout << "    2. Rata-rata (nilai 0-100 dicari bergantian)" << endl;
    cout << "    3. Terburuk  (nilai tidak ada di data)" << endl;
    cout << "    4. Ketiganya" << endl;
    int pilih = bacaAngka("  Pilihan (1-4): ", 1, 4);
    cout << "  Mengukur..." << endl;
    if (pilih == 4) {
        for (int k = 1; k <= 3; k++) ujiKasus(k);
    } else {
        ujiKasus(pilih);
    }
    cout << "  (tersimpan di " << FILE_HASIL << ")" << endl;
}

// ---------------------------------------------------------------------
// MENU 4: TABEL PERBANDINGAN
// ---------------------------------------------------------------------
void menuTabel() {
    if (hasil.empty()) {
        cout << "\n  Belum ada hasil. Jalankan menu 3 dulu." << endl;
        return;
    }
    cout << "\n  ";
    cout.width(5);   cout << "No";
    cout.width(12);  cout << "Kasus";
    cout.width(10);  cout << "n";
    cout.width(16);  cout << "Iteratif (ns)";
    cout.width(16);  cout << "Rekursif (ns)";
    cout << "Rek/Iter" << endl;
    cout << "  " << string(71, '-') << endl;
    for (size_t i = 0; i < hasil.size(); i++) {
        double rasio = hasil[i].iter > 0 ? hasil[i].rek / hasil[i].iter : 0;
        cout << "  ";
        cout.width(5);   cout << i + 1;
        cout.width(12);  cout << namaKasus(hasil[i].kasus);
        cout.width(10);  cout << hasil[i].n;
        cout.width(16);  cout << hasil[i].iter;
        cout.width(16);  cout << hasil[i].rek;
        cout << rasio << "x" << endl;
    }
    cout << "  Grafik: jalankan  python generate_graph.py" << endl;
}

// ---------------------------------------------------------------------
int main() {
    cout << left << fixed;                      // rata kiri, desimal tetap
    cout.precision(2);                          // 2 angka di belakang koma
    muatDataset();
    siapkanFile();

    cout << "==============================================================" << endl;
    cout << "   BINARY SEARCH : ITERATIF vs REKURSIF  -  O(log n)" << endl;
    cout << "   Studi kasus   : Students Performance in Exams (Kaggle)" << endl;
    cout << "==============================================================" << endl;
    if (dasar.empty()) {
        cout << "  ERROR: StudentsPerformance.csv tidak ditemukan / kosong." << endl;
        cout << "  Taruh file dataset di folder yang sama dengan program ini." << endl;
        return 1;
    }
    cout << "  Dataset terbaca: " << dasar.size() << " baris (diulang jika n lebih besar)." << endl;
    buatData(ukuranInput);

    while (true) {
        cout << "\n----------------------- MENU -----------------------" << endl;
        cout << "  Input size (n) saat ini: " << ukuranInput << endl;
        cout << "  1. Atur input size" << endl;
        cout << "  2. Pencarian data (iteratif / rekursif + running time)" << endl;
        cout << "  3. Uji running time (terbaik / rata-rata / terburuk)" << endl;
        cout << "  4. Lihat tabel perbandingan" << endl;
        cout << "  0. Keluar" << endl;
        int pilih = bacaAngka("  Pilihan: ", 0, 4);
        if (pilih == 0) break;
        else if (pilih == 1) menuAturInput();
        else if (pilih == 2) menuPencarian();
        else if (pilih == 3) menuUjiRunningTime();
        else if (pilih == 4) menuTabel();
    }
    cout << "\nTerima kasih!" << endl;
    return 0;
}