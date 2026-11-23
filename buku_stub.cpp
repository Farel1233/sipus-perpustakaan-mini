// =====================================================================
//  buku_stub.cpp  -  IMPLEMENTASI SEMENTARA Modul Buku (milik Mahasiswa A)
//
//  Mengikuti prototipe "Modul Buku (Mahasiswa A)" pada kerangka sipus.h di dokumen
//  tugas. HANYA untuk demo & pengujian Modul B. Saat integrasi final, HAPUS file ini
//  dari proses kompilasi dan pakai buku.cpp milik Mahasiswa A.
// =====================================================================
#include "sipus.h"

#include <iomanip>
#include <iostream>

using namespace std;

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    d.kapasitas = kapasitasAwal;
    d.n = 0;
    d.data = new Buku[d.kapasitas]();
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (cariKode(d, b.kode) != nullptr) return false;                 // kode harus unik
    if (b.stok < 0 || b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (d.data == nullptr || d.n == d.kapasitas) {                    // pembesaran kapasitas
        int kapBaru = (d.kapasitas > 0) ? d.kapasitas * 2 : KAPASITAS_AWAL;
        Buku* tmp = new Buku[kapBaru]();
        for (int i = 0; i < d.n; ++i) tmp[i] = d.data[i];
        delete[] d.data;
        d.data = tmp;
        d.kapasitas = kapBaru;
    }
    d.data[d.n++] = b;
    return true;
}

// CATATAN INTEGRASI: aturan "buku yang masih dipinjam tidak boleh dihapus" butuh data
// transaksi. Panggil bukuMasihDipinjam(transaksi, kode) (Modul B) SEBELUM hapusBuku().
bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; ++j) d.data[j] = d.data[j + 1];   // geser ke kiri
            d.n--;
            return true;
        }
    }
    return false;
}

static string kecil(const string& s) {
    string h = s;
    for (size_t i = 0; i < h.size(); ++i)
        if (h[i] >= 'A' && h[i] <= 'Z') h[i] = static_cast<char>(h[i] - 'A' + 'a');
    return h;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string kunci = kecil(kata);
    int ketemu = 0;
    for (int i = 0; i < d.n; ++i) {
        if (kecil(d.data[i].judul).find(kunci) != string::npos) {
            cout << d.data[i].kode << "  " << d.data[i].judul << "  (stok " << d.data[i].stok << ")\n";
            ++ketemu;
        }
    }
    if (ketemu == 0) cout << "Tidak ada buku dengan judul mengandung \"" << kata << "\".\n";
}

// Selection sort manual; yang ditukar adalah record Buku utuh.
void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int min = i;
        for (int j = i + 1; j < d.n; ++j)
            if (d.data[j].kode < d.data[min].kode) min = j;
        if (min != i) {
            Buku tmp = d.data[i];
            d.data[i] = d.data[min];
            d.data[min] = tmp;
        }
    }
}

// Binary search rekursif (array HARUS sudah terurut menurut kode).
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;                       // base case: tidak ditemukan
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;       // base case: ditemukan
    if (kode < arr[tengah].kode) return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

void tampilBuku(const DaftarBuku& d) {
    cout << left << setw(10) << "Kode" << setw(30) << "Judul" << setw(14) << "Kategori"
         << setw(6) << "Stok" << "\n";
    for (int i = 0; i < d.n; ++i) {
        int k = d.data[i].kategori;
        string nama = (k >= 0 && k < JML_KATEGORI) ? NAMA_KATEGORI[k] : "?";
        cout << left << setw(10) << d.data[i].kode << setw(30) << d.data[i].judul
             << setw(14) << nama << setw(6) << d.data[i].stok << "\n";
    }
}

void isiBukuContoh(DaftarBuku& d) {
    tambahBuku(d, Buku{"BK-001", "Dasar Pemrograman C++", "A. Penulis", 0, 2023, 2, 0});
    tambahBuku(d, Buku{"BK-002", "Sistem Basis Data", "B. Penulis", 1, 2022, 1, 0});
    tambahBuku(d, Buku{"BK-003", "Jaringan Komputer", "C. Penulis", 2, 2021, 3, 0});
    tambahBuku(d, Buku{"BK-004", "Kalkulus Dasar", "D. Penulis", 3, 2020, 3, 0});
    tambahBuku(d, Buku{"BK-005", "Pengantar Ilmu Pengetahuan", "E. Penulis", 4, 2024, 3, 0});
}
