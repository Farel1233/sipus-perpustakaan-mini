// =====================================================================
//  buku.cpp  -  Modul Buku (Mahasiswa A): F1 kelola buku, F5 pencarian, F6 pengurutan
//  Array of struct dinamis (new[]/delete[]), pembesaran kapasitas, pengurutan manual.
// =====================================================================
#include "sipus.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// ---------------------------------------------------------------------
// Pembantu string
// ---------------------------------------------------------------------
static string kecil(const string& s) {
    string h = s;
    for (size_t i = 0; i < h.size(); ++i)
        if (h[i] >= 'A' && h[i] <= 'Z') h[i] = static_cast<char>(h[i] - 'A' + 'a');
    return h;
}

// Memotong teks panjang agar tabel tetap rapi.
static string potong(const string& s, size_t lebar) {
    if (s.size() < lebar) return s;
    return s.substr(0, lebar - 4) + "...";
}

// ---------------------------------------------------------------------
// Memori dinamis
// ---------------------------------------------------------------------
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

// Mengembalikan POINTER ke record asli (nullptr bila tidak ada) agar pemanggil
// seperti pinjamBuku() dapat langsung mengubah stok lewat operator panah.
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

// ---------------------------------------------------------------------
// Validasi
// ---------------------------------------------------------------------
// Format sah: "BK-" diikuti 3 sampai 6 digit angka.
bool kodeBukuValid(const string& kode) {
    if (kode.size() < 6 || kode.size() > 9) return false;
    if (kode.compare(0, 3, "BK-") != 0) return false;
    for (size_t i = 3; i < kode.size(); ++i)
        if (kode[i] < '0' || kode[i] > '9') return false;
    return true;
}

string kodeBukuBerikutnya(const DaftarBuku& d) {
    int maks = 0;
    for (int i = 0; i < d.n; ++i) {
        if (kodeBukuValid(d.data[i].kode)) {
            int angka = stoi(d.data[i].kode.substr(3));
            if (angka > maks) maks = angka;
        }
    }
    ostringstream os;
    os << "BK-" << setfill('0') << setw(3) << (maks + 1);
    return os.str();
}

// Mengembalikan alasan penolakan, atau string kosong bila data layak ditambahkan.
string alasanTolakBuku(const DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) return "Format kode tidak valid. Gunakan format BK-001.";
    for (int i = 0; i < d.n; ++i)
        if (d.data[i].kode == b.kode) return "Kode " + b.kode + " sudah terdaftar.";
    if (rapikan(b.judul).empty()) return "Judul tidak boleh kosong.";
    if (rapikan(b.penulis).empty()) return "Penulis tidak boleh kosong.";
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return "Kategori tidak valid.";
    if (b.tahun < 1000 || b.tahun > 9999) return "Tahun terbit tidak valid.";
    if (b.stok < 0) return "Stok harus berupa angka >= 0.";
    if (b.totalDipinjam < 0) return "Total dipinjam tidak boleh negatif.";
    return "";
}

// ---------------------------------------------------------------------
// F1: tambah, ubah, hapus
// ---------------------------------------------------------------------
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!alasanTolakBuku(d, b).empty()) return false;
    if (d.data == nullptr || d.n == d.kapasitas) {          // pembesaran kapasitas x2
        int kapBaru = (d.kapasitas > 0) ? d.kapasitas * 2 : KAPASITAS_AWAL;
        Buku* tmp = new Buku[kapBaru]();
        for (int i = 0; i < d.n; ++i) tmp[i] = d.data[i];
        delete[] d.data;
        d.data = tmp;
        d.kapasitas = kapBaru;
    }
    Buku baru = b;
    baru.judul = rapikan(b.judul);
    baru.penulis = rapikan(b.penulis);
    d.data[d.n++] = baru;
    return true;
}

// String kosong atau TIDAK_DIUBAH berarti field dipertahankan. Semua nilai baru
// divalidasi dulu, baru diterapkan (tidak ada perubahan setengah jalan).
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    string j = rapikan(judul), pn = rapikan(penulis);
    if (kategori != TIDAK_DIUBAH && (kategori < 0 || kategori >= JML_KATEGORI)) return false;
    if (tahun != TIDAK_DIUBAH && (tahun < 1000 || tahun > 9999)) return false;
    if (stok != TIDAK_DIUBAH && stok < 0) return false;

    if (!j.empty()) p->judul = j;
    if (!pn.empty()) p->penulis = pn;
    if (kategori != TIDAK_DIUBAH) p->kategori = kategori;
    if (tahun != TIDAK_DIUBAH) p->tahun = tahun;
    if (stok != TIDAK_DIUBAH) p->stok = stok;
    return true;
}

// CATATAN: aturan "buku yang masih dipinjam tidak boleh dihapus" diperiksa oleh menu
// lewat bukuMasihDipinjam(transaksi, kode) SEBELUM hapusBuku() dipanggil.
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

// ---------------------------------------------------------------------
// F5: pencarian
// ---------------------------------------------------------------------
// Pencarian potongan judul, tidak peka huruf besar/kecil (std::string::find).
void cariJudul(const DaftarBuku& d, const string& kata) {
    string kunci = kecil(rapikan(kata));
    int ketemu = 0;
    if (!kunci.empty()) {
        for (int i = 0; i < d.n; ++i) {
            if (kecil(d.data[i].judul).find(kunci) != string::npos) {
                cout << d.data[i].kode << "  " << d.data[i].judul << "  (stok "
                     << d.data[i].stok << ")\n";
                ++ketemu;
            }
        }
    }
    if (ketemu == 0) cout << "Tidak ada buku dengan judul mengandung \"" << kata << "\".\n";
}

// Binary search rekursif. Array HARUS sudah terurut menurut kode.
//   Base case 1: kiri > kanan  -> tidak ditemukan (-1)
//   Base case 2: arr[tengah] == kode -> indeks tengah
//   Recursive  : cari di setengah kiri atau setengah kanan
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode) return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// ---------------------------------------------------------------------
// F6: pengurutan manual (selection sort, menukar RECORD UTUH)
// ---------------------------------------------------------------------
// true bila x harus berada SEBELUM y. Seri diputus dengan kode agar hasil stabil.
static bool lebihAwal(const Buku& x, const Buku& y, KriteriaUrut k) {
    switch (k) {
    case URUT_KODE:
        return x.kode < y.kode;
    case URUT_JUDUL: {
        string a = kecil(x.judul), b = kecil(y.judul);
        if (a != b) return a < b;
        return x.kode < y.kode;
    }
    case URUT_DIPINJAM:
        if (x.totalDipinjam != y.totalDipinjam) return x.totalDipinjam > y.totalDipinjam;
        return x.kode < y.kode;
    }
    return false;
}

void urutkan(DaftarBuku& d, KriteriaUrut kriteria) {
    for (int i = 0; i < d.n - 1; ++i) {
        int terkecil = i;
        for (int j = i + 1; j < d.n; ++j)
            if (lebihAwal(d.data[j], d.data[terkecil], kriteria)) terkecil = j;
        if (terkecil != i) {
            Buku tmp = d.data[i];                // tukar seluruh struct Buku
            d.data[i] = d.data[terkecil];
            d.data[terkecil] = tmp;
        }
    }
}

void urutkanKode(DaftarBuku& d) { urutkan(d, URUT_KODE); }
void urutkanJudul(DaftarBuku& d) { urutkan(d, URUT_JUDUL); }
void urutkanDipinjam(DaftarBuku& d) { urutkan(d, URUT_DIPINJAM); }

// ---------------------------------------------------------------------
// Tampilan
// ---------------------------------------------------------------------
void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << "Belum ada data buku.\n";
        return;
    }
    const int lebar = 9 + 28 + 18 + 13 + 7 + 6 + 9;
    cout << string(lebar, '-') << "\n";
    cout << left << setw(9) << "Kode" << setw(28) << "Judul" << setw(18) << "Penulis"
         << setw(13) << "Kategori" << setw(7) << "Tahun" << setw(6) << "Stok" << setw(9) << "Dipinjam"
         << "\n";
    cout << string(lebar, '-') << "\n";
    for (int i = 0; i < d.n; ++i) {
        const Buku& b = d.data[i];
        string kat = (b.kategori >= 0 && b.kategori < JML_KATEGORI) ? NAMA_KATEGORI[b.kategori] : "?";
        cout << left << setw(9) << b.kode << setw(28) << potong(b.judul, 28)
             << setw(18) << potong(b.penulis, 18) << setw(13) << kat << setw(7) << b.tahun
             << setw(6) << b.stok << setw(9) << b.totalDipinjam << "\n";
    }
    cout << string(lebar, '-') << "\n";
    cout << "Total judul: " << d.n << " (kapasitas array: " << d.kapasitas << ")\n";
}

void tampilDetailBuku(const Buku& b) {
    string kat = (b.kategori >= 0 && b.kategori < JML_KATEGORI) ? NAMA_KATEGORI[b.kategori] : "?";
    cout << "Kode          : " << b.kode << "\n"
         << "Judul         : " << b.judul << "\n"
         << "Penulis       : " << b.penulis << "\n"
         << "Kategori      : " << kat << "\n"
         << "Tahun         : " << b.tahun << "\n"
         << "Stok          : " << b.stok << "\n"
         << "Total dipinjam: " << b.totalDipinjam << "\n";
}

// Data demo untuk program utama dengan opsi --demo dan untuk pengujian.
void isiBukuContoh(DaftarBuku& d) {
    tambahBuku(d, Buku{"BK-001", "Dasar Pemrograman C++", "A. Penulis", 0, 2023, 2, 0});
    tambahBuku(d, Buku{"BK-002", "Sistem Basis Data", "B. Penulis", 1, 2022, 1, 0});
    tambahBuku(d, Buku{"BK-003", "Jaringan Komputer", "C. Penulis", 2, 2021, 3, 0});
    tambahBuku(d, Buku{"BK-004", "Kalkulus Dasar", "D. Penulis", 3, 2020, 3, 0});
    tambahBuku(d, Buku{"BK-005", "Pengantar Ilmu Pengetahuan", "E. Penulis", 4, 2024, 3, 0});
}
