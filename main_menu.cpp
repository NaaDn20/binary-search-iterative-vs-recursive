#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <chrono>
using namespace std;
using namespace std::chrono;

int maksN = 1000;
const int REPETISI = 1000;
const int PUTARAN = 2;
const string FILE_HASIL = "hasil_running_time.csv";

struct Siswa {
    int id;
    int mat;
    int baca;
    int tulis;
    int nilai;
};

struct Hasil {
    int kasus;
    int n;
    double iter;
    double rek;
};

vector<Siswa> dasar;
vector<Siswa> dataUrut;
vector<Hasil> hasil;
int ukuranInput = 1000;

int cariIteratif(const vector<Siswa>& a, int target) {
    int kiri = 0, kanan = a.size() - 1;
    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        if (a[tengah].nilai == target) {
            return tengah;
        } else if (a[tengah].nilai < target) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1;
}

int cariRekursif(const vector<Siswa>& a, int kiri, int kanan, int target) {
    if (kiri > kanan) {
        return -1;
    }
    int tengah = (kiri + kanan) / 2;
    if (a[tengah].nilai == target) {
        return tengah;
    } else if (a[tengah].nilai < target) {
        return cariRekursif(a, tengah + 1, kanan, target);
    } else {
        return cariRekursif(a, kiri, tengah - 1, target);
    }
}

void muatDataset() {
    ifstream file("StudentsPerformance.csv");
    if (!file.is_open()) return;

    string baris;
    getline(file, baris);
    while (getline(file, baris)) {
        baris.erase(remove(baris.begin(), baris.end(), '"'), baris.end());
        baris.erase(remove(baris.begin(), baris.end(), '\r'), baris.end());

        size_t p3 = baris.rfind(',');
        if (p3 == string::npos || p3 == 0) continue;
        size_t p2 = baris.rfind(',', p3 - 1);
        if (p2 == string::npos || p2 == 0) continue;
        size_t p1 = baris.rfind(',', p2 - 1);
        if (p1 == string::npos) continue;

        string sMat = baris.substr(p1 + 1, p2 - p1 - 1);
        string sBaca = baris.substr(p2 + 1, p3 - p2 - 1);
        string sTulis = baris.substr(p3 + 1);
        if (sMat.empty() || sBaca.empty() || sTulis.empty()) continue;

        Siswa s;
        s.mat = stoi(sMat);
        s.baca = stoi(sBaca);
        s.tulis = stoi(sTulis);
        s.nilai = (s.mat + s.baca + s.tulis + 1) / 3;
        s.id = 0;
        dasar.push_back(s);
    }
}

bool lebihKecil(const Siswa& a, const Siswa& b) {
    return a.nilai < b.nilai;
}

void buatData(int n) {
    dataUrut.clear();
    for (int i = 0; i < n; i++) {
        Siswa s = dasar[i];
        s.id = i + 1;
        dataUrut.push_back(s);
    }
    sort(dataUrut.begin(), dataUrut.end(), lebihKecil);
    ukuranInput = n;
}

double ukurWaktu(int algo, int target, bool rataRata) {
    double terbaik = -1;
    for (int p = 0; p < PUTARAN; p++) {
        int t;
        if (rataRata) {
            t = 0;
        } else {
            t = target;
        }

        steady_clock::time_point mulai = steady_clock::now();
        for (int i = 0; i < REPETISI; i++) {
            if (rataRata) {
                t++;
                if (t > 100) {
                    t = 0;
                }
            }
            if (algo == 1) {
                cariIteratif(dataUrut, t);
            } else {
                cariRekursif(dataUrut, 0, dataUrut.size() - 1, t);
            }
        }
        steady_clock::time_point selesai = steady_clock::now();

        double ns = (double)duration_cast<nanoseconds>(selesai - mulai).count() / REPETISI;
        if (terbaik < 0 || ns < terbaik) {
            terbaik = ns;
        }
    }
    return terbaik;
}

void siapkanFile() {
    ifstream cek(FILE_HASIL);
    bool kosong = !cek || cek.peek() == EOF;
    cek.close();
    if (kosong) {
        ofstream f(FILE_HASIL);
        f << "kasus,n,iteratif_ns,rekursif_ns" << endl;
    }
}

void catatHasil(int kasus, int n, double it, double rk) {
    Hasil h = {kasus, n, it, rk};
    hasil.push_back(h);
    ofstream f(FILE_HASIL, ios::app);
    f << kasus << "," << n << "," << it << "," << rk << endl;
}

string namaKasus(int k) {
    if (k == 1) return "Best Case";
    if (k == 2) return "Average Case";
    return "Worst Case";
}

void menuAturInput() {
    int n;
    cout << "\n  Masukkan ukuran input n (1 - " << maksN << "): ";
    cin >> n;
    while (n < 1 || n > maksN) {
        cout << "  Input tidak valid (1 - " << maksN << "): ";
        cin >> n;
    }
    buatData(n);
    cout << "  " << n << " data siswa dibuat dan diurutkan menurut nilai akhir." << endl;
}

void menuPencarian() {
    int algo, target;
    cout << "\n  Pilih algoritma:  1. Iteratif   2. Rekursif" << endl;
    cout << "  Pilihan (1/2): ";
    cin >> algo;
    while (algo < 1 || algo > 2) {
        cout << "  Input tidak valid (1 - 2): ";
        cin >> algo;
    }

    cout << "  Nilai akhir yang dicari (0 - 100): ";
    cin >> target;
    while (target < 0 || target > 100) {
        cout << "  Input tidak valid (0 - 100): ";
        cin >> target;
    }

    int idx;
    if (algo == 1) {
        idx = cariIteratif(dataUrut, target);
    } else {
        idx = cariRekursif(dataUrut, 0, dataUrut.size() - 1, target);
    }
    double ns = ukurWaktu(algo, target, false);

    if (algo == 1) {
        cout << "\n  Algoritma : Binary Search Iteratif" << endl;
    } else {
        cout << "\n  Algoritma : Binary Search Rekursif" << endl;
    }

    cout << "  Input (n) : " << ukuranInput << endl;
    if (idx == -1) {
        cout << "  Hasil     : nilai akhir " << target << " TIDAK ditemukan." << endl;
    } else {
        const Siswa& s = dataUrut[idx];
        cout << "  Hasil     : ditemukan di indeks " << idx << endl;
        cout << "  Siswa     : ID " << s.id << ", math " << s.mat << ", reading " << s.baca << ", writing " << s.tulis << ", nilai akhir " << s.nilai << endl;
    }
    cout << "  Running time : " << ns << " ns" << endl;
}

void ujiKasus(int kasus) {
    int target = 0;
    bool rata = false;
    if (kasus == 1) {
        target = dataUrut[(ukuranInput - 1) / 2].nilai;
    } else if (kasus == 2) {
        rata = true;
    } else {
        target = 101;
    }

    double it = ukurWaktu(1, target, rata);
    double rk = ukurWaktu(2, target, rata);
    catatHasil(kasus, ukuranInput, it, rk);

    cout << "  ";
    cout.width(13); cout << namaKasus(kasus);
    cout << " | Iteratif ";
    cout.width(8); cout << it;
    cout << " ns | Rekursif ";
    cout.width(8); cout << rk;
    cout << " ns" << endl;
}

void menuUjiRunningTime() {
    int pilih;
    cout << "\n  Uji running time untuk n = " << ukuranInput << endl;
    cout << "    1. Best Case    (nilai tepat di tengah data)" << endl;
    cout << "    2. Average Case (nilai 0-100 dicari bergantian)" << endl;
    cout << "    3. Worst Case   (nilai tidak ada di data)" << endl;
    cout << "    4. Ketiganya" << endl;
    cout << "  Pilihan (1-4): ";
    cin >> pilih;
    while (pilih < 1 || pilih > 4) {
        cout << "  Input tidak valid (1 - 4): ";
        cin >> pilih;
    }

    cout << "  Mengukur..." << endl;
    if (pilih == 4) {
        for (int k = 1; k <= 3; k++) ujiKasus(k);
    } else {
        ujiKasus(pilih);
    }
    cout << "  (tersimpan di " << FILE_HASIL << ")" << endl;
}

void menuTabel() {
    if (hasil.empty()) {
        cout << "\n  Belum ada hasil. Jalankan menu 3 dulu." << endl;
        return;
    }
    cout << "\n  ";
    cout.width(5); cout << "No";
    cout.width(15); cout << "Kasus";
    cout.width(10); cout << "n";
    cout.width(16); cout << "Iteratif (ns)";
    cout.width(16); cout << "Rekursif (ns)";
    cout << "Rek/Iter" << endl;
    cout << "  " << string(74, '-') << endl;
    for (size_t i = 0; i < hasil.size(); i++) {
        double rasio;
        if (hasil[i].iter > 0){
            rasio = hasil[i].rek / hasil[i].iter;
        } else {
            rasio = 0;
        }
        cout << "  ";
        cout.width(5); cout << i + 1;
        cout.width(15); cout << namaKasus(hasil[i].kasus);
        cout.width(10); cout << hasil[i].n;
        cout.width(16); cout << hasil[i].iter;
        cout.width(16); cout << hasil[i].rek;
        cout << rasio << "x" << endl;
    }
    cout << "  Grafik: jalankan  python generate_graph.py" << endl;
}

int main() {
    cout << left << fixed;
    cout.precision(2);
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
    maksN = dasar.size();
    ukuranInput = maksN;
    cout << "  Dataset terbaca: " << dasar.size() << " baris." << endl;
    buatData(ukuranInput);

    while (true) {
        int pilih;
        cout << "\n----------------------- MENU -----------------------" << endl;
        cout << "  Input size (n) saat ini: " << ukuranInput << endl;
        cout << "  1. Atur input size" << endl;
        cout << "  2. Pencarian data (iteratif / rekursif + running time)" << endl;
        cout << "  3. Uji running time (best case / average case / worst case)" << endl;
        cout << "  4. Lihat tabel perbandingan" << endl;
        cout << "  0. Keluar" << endl;
        cout << "  Pilihan (0 - 4): ";
        cin >> pilih;
        while (pilih < 0 || pilih > 4) {
            cout << "  Input tidak valid (0 - 4): ";
            cin >> pilih;
        }

        if (pilih == 0) break;
        else if (pilih == 1) menuAturInput();
        else if (pilih == 2) menuPencarian();
        else if (pilih == 3) menuUjiRunningTime();
        else if (pilih == 4) menuTabel();
    }
    cout << "\nTerima kasih!" << endl;
    return 0;
}