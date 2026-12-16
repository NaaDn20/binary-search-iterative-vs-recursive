"""
Membuat grafik running time Binary Search Iteratif vs Rekursif
dari file hasil_running_time.csv (dibuat otomatis oleh main.cpp).

Cara pakai:
    pip install matplotlib
    python generate_graph.py

Output: grafik_terbaik.png, grafik_rata_rata.png, grafik_terburuk.png
(hanya untuk kasus uji yang ada datanya)
"""
import csv
import matplotlib.pyplot as plt

NAMA_KASUS = {
    1: ("Terbaik", "grafik_terbaik.png"),
    2: ("Rata-rata", "grafik_rata_rata.png"),
    3: ("Terburuk", "grafik_terburuk.png"),
}


def baca_csv(nama_file):
    data = {1: [], 2: [], 3: []}
    with open(nama_file, newline="") as f:
        for baris in csv.DictReader(f):
            kasus = int(baris["kasus"])
            data[kasus].append(
                (int(baris["n"]), float(baris["iteratif_ns"]), float(baris["rekursif_ns"]))
            )
    return data


def buat_grafik(kasus, titik):
    # Jika n yang sama diukur lebih dari sekali, pakai pengukuran terakhir
    unik = {}
    for n_, it_, rk_ in titik:
        unik[n_] = (n_, it_, rk_)
    titik = sorted(unik.values())     # urutkan berdasarkan n
    n = [t[0] for t in titik]
    iteratif = [t[1] for t in titik]
    rekursif = [t[2] for t in titik]
    nama, file_out = NAMA_KASUS[kasus]

    plt.figure(figsize=(10, 6))
    plt.plot(n, iteratif, marker="o", label="Iteratif", color="blue")
    plt.plot(n, rekursif, marker="s", label="Rekursif", color="red")
    plt.title(f"Running Time Binary Search: Iteratif vs Rekursif\nKasus {nama}")
    plt.xlabel("Ukuran input (n, skala logaritmik)")
    plt.ylabel("Waktu per pencarian (nanodetik)")
    plt.xscale("log")                 # O(log n) tampak sebagai garis lurus
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(file_out, dpi=300)
    plt.close()
    print(f"Grafik disimpan: {file_out}")


if __name__ == "__main__":
    try:
        semua = baca_csv("hasil_running_time.csv")
    except FileNotFoundError:
        print("ERROR: hasil_running_time.csv tidak ditemukan.")
        print("Jalankan aplikasi C++ dulu (menu 4 atau 5) agar file hasil terbentuk.")
        raise SystemExit(1)

    ada = False
    for kasus, titik in semua.items():
        if titik:
            buat_grafik(kasus, titik)
            ada = True
    if not ada:
        print("ERROR: CSV kosong. Jalankan uji running time di aplikasi dulu.")