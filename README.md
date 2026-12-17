# Perbandingan Efisiensi Binary Search Iteratif dan Rekursif (C++)

Proyek ini dibuat untuk memenuhi **Tugas Besar Analisis Kompleksitas Algoritma (AKA)**. Program membandingkan efisiensi waktu eksekusi (*running time*) algoritma **Binary Search** versi **iteratif** dan **rekursif** pada tiga skenario pengujian (*Best Case*, *Average Case*, dan *Worst Case*) menggunakan dataset **Students Performance in Exams** dari Kaggle.

## Struktur Proyek

```text
.
├── main_menu.cpp             # Program utama C++ (baca CSV, sorting, Binary Search, & benchmark)
├── StudentsPerformance.csv   # Dataset Kaggle (1.000 baris data nilai siswa)
├── hasil_running_time.csv    # File CSV keluaran hasil pengukuran waktu eksekusi
├── generate_graph.py         # Skrip Python (matplotlib) untuk visualisasi grafik
└── README.md                 # Dokumentasi proyek
```

## Prasyarat

- **Compiler C++** dengan dukungan C++11 atau lebih baru (misalnya `g++`) untuk `std::chrono::steady_clock`.
- **Python 3** beserta library `matplotlib` untuk membuat grafik hasil pengujian.

## Cara Menjalankan

### 1. Kompilasi dan Jalankan Program C++

Pastikan file `StudentsPerformance.csv` berada di folder yang sama dengan `main_menu.cpp`.

```bash
g++ main_menu.cpp -o main
```

Jalankan hasil kompilasi:

```bash
# Linux / macOS / WSL
./main

# Windows (CMD / PowerShell)
main.exe
```

### 2. Pilihan Menu Utama

1. Mengatur ukuran input ($n$)
2. Pencarian data (iteratif / rekursif)
3. Uji *running time* (*Best*, *Average*, dan *Worst Case*)
4. Menampilkan tabel perbandingan

### 3. Generate Grafik Perbandingan

Setelah program menghasilkan `hasil_running_time.csv`, instal `matplotlib` (jika belum terpasang) lalu jalankan skrip grafik:

```bash
pip install matplotlib
python generate_graph.py
```

## Metodologi Pengujian

- **Pengukur waktu:** `std::chrono::steady_clock` dalam satuan **nanodetik (ns)**.
- **Ukuran input ($n$):** `10, 20, 40, 60, 80, 100, 200, 400, 600, 800, 1000`.
- **Parameter pengukuran (*default*):**
  - `REPETISI = 1000`: satu blok *timer* menjalankan `REPETISI` kali pencarian, lalu total durasi dibagi `REPETISI` untuk mendapatkan rata-rata waktu per pencarian.
  - `PUTARAN = 2`: blok pengukuran diulang sebanyak `PUTARAN` kali dan nilai waktu tercepat (`terbaik`) diambil guna meminimalkan gangguan proses latar belakang sistem operasi.
- **Skenario kasus uji:**
  - **Best Case:** target tepat berada di indeks tengah (`tengah`).
  - **Average Case:** target bergantian memutar nilai `0–100` sepanjang `REPETISI` kali pencarian.
  - **Worst Case:** target tidak ditemukan di dalam data.

## Kompleksitas Teoretis

| Skenario | Iteratif | Rekursif |
| :--- | :---: | :---: |
| *Best Case* (Waktu) | $\Theta(1)$ | $\Theta(1)$ |
| *Average Case* (Waktu) | $\Theta(\log n)$ | $\Theta(\log n)$ |
| *Worst Case* (Waktu) | $\Theta(\log n)$ | $\Theta(\log n)$ |
| Ruang Tambahan (*Auxiliary Space*) | $O(1)$ | $O(\log n)$ |

## Ringkasan Hasil Pengujian (ns)

| $n$ | Avg Iteratif | Avg Rekursif | Best Iteratif | Best Rekursif | Worst Iteratif | Worst Rekursif |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 10 | 54,80 | 59,70 | 12,00 | 13,20 | 60,70 | 54,70 |
| 20 | 57,50 | 71,70 | 14,60 | 14,50 | 71,90 | 79,30 |
| 40 | 50,50 | 53,50 | 13,10 | 13,90 | 83,50 | 107,80 |
| 60 | 82,00 | 91,80 | 14,70 | 8,60 | 78,50 | 100,80 |
| 80 | 52,00 | 58,70 | 12,10 | 12,40 | 115,60 | 154,90 |
| 100 | 89,70 | 100,10 | 1.453,90 | 242,20 | 105,70 | 95,60 |
| 200 | 91,40 | 104,90 | 16,00 | 16,10 | 115,90 | 108,10 |
| 400 | 98,50 | 114,30 | 14,70 | 15,00 | 217,30 | 152,20 |
| 600 | 128,50 | 143,30 | 13,80 | 14,20 | 164,70 | 182,10 |
| 800 | 97,50 | 107,90 | 14,60 | 11,60 | 128,90 | 133,20 |
| 1000 | 119,00 | 117,50 | 13,40 | 13,90 | 142,70 | 180,20 |

## Kesimpulan Singkat

- Performa aktual kedua algoritma sesuai dengan teori: **konstan ($\Theta(1)$)** pada *best case* (di kisaran 12,00–16,00 ns untuk iteratif dan 8,60–16,10 ns untuk rekursif di luar lonjakan *noise* pada $n = 100$) serta meningkat secara **logaritmik ($\Theta(\log n)$)** pada *average case* dan *worst case*.
- Versi **iteratif** cenderung lebih cepat pada mayoritas pengujian: **10 dari 11** titik di *average case* (selisih 3,00–15,80 ns sebelum bersilangan tipis di $n = 1.000$) serta **7 dari 11** titik di *best case* dan *worst case*, sekaligus lebih hemat memori ($O(1)$ tanpa *overhead call stack* seperti pada rekursif).
- Variasi waktu naik-turun maupun lonjakan tajam sesaat (seperti $n = 100$ *best case* dan $n = 400$ *worst case*) dipengaruhi sensitivitas pengukuran skala nanodetik terhadap faktor sistem (*OS scheduling*, *cache* CPU, *branch prediction*, perubahan *clock* prosesor) serta sebaran nilai pada pengujian *average case*.

## Grafik

<!-- Ganti nama file di bawah sesuai gambar grafik yang diunggah ke repositori -->
- *Average Case*: `![Average Case](path/ke/grafik_average.png)`
- *Best Case*: `![Best Case](path/ke/grafik_best.png)`
- *Worst Case*: `![Worst Case](path/ke/grafik_worst.png)`

## Anggota Kelompok

| Nama | NIM | Pembagian Tugas |
| :--- | :--- | :--- |
| [Nama Anggota 1] | [NIM] | Pengolahan dataset & implementasi iteratif |
| [Nama Anggota 2] | [NIM] | Implementasi rekursif & *benchmarking* |
| [Nama Anggota 3] | [NIM] | Visualisasi grafik, analisis perbandingan & laporan |