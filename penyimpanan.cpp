// =====================================================================
//  penyimpanan.cpp  -  Fitur tambahan 3.1a: simpan & muat data ke berkas teks (<fstream>)
//
//  Format (satu rekaman per baris, dipisah tanda '|'):
//    <awalan>buku.txt      : kode|judul|penulis|kategori|tahun|stok|totalDipinjam
//    <awalan>anggota.txt   : id|nama|prodi|sedangPinjam
//    <awalan>transaksi.txt : nomor|idAnggota|kodeBuku|hp|bp|tp|hk|bk|tk|selesai|denda
//  Baris pertama tiap berkas adalah header versi. Karakter '|' dalam teks diganti '/'
//  saat menyimpan agar format tidak rusak.
// =====================================================================
#include "sipus.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static const char PEMISAH = '|';
static const int MAKS_FIELD = 12;
static const string HEADER_BUKU = "SIPUS-BUKU 1";
static const string HEADER_ANGGOTA = "SIPUS-ANGGOTA 1";
static const string HEADER_TRANSAKSI = "SIPUS-TRANSAKSI 1";

// Hasil pemuatan satu berkas
const int BERKAS_OK = 0;
const int BERKAS_TIDAK_ADA = 1;
const int BERKAS_RUSAK = 2;

// ---------------------------------------------------------------------
// Pembantu
// ---------------------------------------------------------------------
static string bersih(const string& s) {
    string h = s;
    for (size_t i = 0; i < h.size(); ++i) {
        if (h[i] == PEMISAH) h[i] = '/';
        else if (h[i] == '\n' || h[i] == '\r') h[i] = ' ';
    }
    return h;
}

// Memecah baris menjadi bagian[]; mengembalikan jumlah bagian (maks+1 bila terlalu banyak).
static int pecah(const string& baris, string bagian[], int maks) {
    int n = 0;
    string cur;
    for (size_t i = 0; i <= baris.size(); ++i) {
        if (i == baris.size() || baris[i] == PEMISAH) {
            if (n >= maks) return maks + 1;
            bagian[n++] = cur;
            cur.clear();
        } else {
            cur += baris[i];
        }
    }
    return n;
}

// Bilangan bulat tak negatif, 1-9 digit.
static bool keInt(const string& s, int& hasil) {
    if (s.empty() || s.size() > 9) return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i] < '0' || s[i] > '9') return false;
    hasil = stoi(s);
    return true;
}

static void catatRusak(string& pesan, const string& path, int baris, const string& alasan) {
    ostringstream os;
    os << path << " baris " << baris << ": " << alasan;
    pesan = os.str();
}

// ---------------------------------------------------------------------
// MENYIMPAN
// ---------------------------------------------------------------------
static bool simpanBuku(const string& path, const DaftarBuku& b) {
    ofstream out(path.c_str());
    if (!out) return false;
    out << HEADER_BUKU << "\n";
    for (int i = 0; i < b.n; ++i) {
        const Buku& k = b.data[i];
        out << k.kode << PEMISAH << bersih(k.judul) << PEMISAH << bersih(k.penulis) << PEMISAH
            << k.kategori << PEMISAH << k.tahun << PEMISAH << k.stok << PEMISAH << k.totalDipinjam << "\n";
    }
    out.close();
    return !out.fail();
}

static bool simpanAnggota(const string& path, const DaftarAnggota& a) {
    ofstream out(path.c_str());
    if (!out) return false;
    out << HEADER_ANGGOTA << "\n";
    for (int i = 0; i < a.n; ++i) {
        const Anggota& g = a.data[i];
        out << g.id << PEMISAH << bersih(g.nama) << PEMISAH << bersih(g.prodi) << PEMISAH
            << g.sedangPinjam << "\n";
    }
    out.close();
    return !out.fail();
}

static bool simpanTransaksi(const string& path, const DaftarTransaksi& t) {
    ofstream out(path.c_str());
    if (!out) return false;
    out << HEADER_TRANSAKSI << "\n";
    for (int i = 0; i < t.n; ++i) {
        const Transaksi& x = t.data[i];
        out << x.nomor << PEMISAH << x.idAnggota << PEMISAH << x.kodeBuku << PEMISAH
            << x.tglPinjam.hari << PEMISAH << x.tglPinjam.bulan << PEMISAH << x.tglPinjam.tahun << PEMISAH
            << x.tglKembali.hari << PEMISAH << x.tglKembali.bulan << PEMISAH << x.tglKembali.tahun << PEMISAH
            << (x.selesai ? 1 : 0) << PEMISAH << x.denda << "\n";
    }
    out.close();
    return !out.fail();
}

bool simpanData(const string& awalan, const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t) {
    bool ok1 = simpanBuku(awalan + "buku.txt", b);
    bool ok2 = simpanAnggota(awalan + "anggota.txt", a);
    bool ok3 = simpanTransaksi(awalan + "transaksi.txt", t);
    return ok1 && ok2 && ok3;
}

// ---------------------------------------------------------------------
// MEMUAT (setiap baris divalidasi ketat)
// ---------------------------------------------------------------------
static int bukaBerkas(ifstream& in, const string& path, const string& header, string& pesan) {
    in.open(path.c_str());
    if (!in) return BERKAS_TIDAK_ADA;
    string baris;
    if (!getline(in, baris) || rapikan(baris) != header) {
        catatRusak(pesan, path, 1, "header tidak dikenali");
        return BERKAS_RUSAK;
    }
    return BERKAS_OK;
}

static int muatBuku(const string& path, DaftarBuku& d, string& pesan) {
    ifstream in;
    int status = bukaBerkas(in, path, HEADER_BUKU, pesan);
    if (status != BERKAS_OK) return status;
    string baris, f[MAKS_FIELD];
    int no = 1;
    while (getline(in, baris)) {
        ++no;
        baris = rapikan(baris);
        if (baris.empty()) continue;
        int kat, thn, stok, total;
        if (pecah(baris, f, 7) != 7 || !keInt(f[3], kat) || !keInt(f[4], thn) || !keInt(f[5], stok) ||
            !keInt(f[6], total)) {
            catatRusak(pesan, path, no, "format baris salah");
            return BERKAS_RUSAK;
        }
        Buku b = {f[0], f[1], f[2], kat, thn, stok, total};
        if (!tambahBuku(d, b)) {
            catatRusak(pesan, path, no, "data buku tidak valid atau kode ganda");
            return BERKAS_RUSAK;
        }
    }
    return BERKAS_OK;
}

static int muatAnggota(const string& path, DaftarAnggota& d, string& pesan) {
    ifstream in;
    int status = bukaBerkas(in, path, HEADER_ANGGOTA, pesan);
    if (status != BERKAS_OK) return status;
    string baris, f[MAKS_FIELD];
    int no = 1;
    while (getline(in, baris)) {
        ++no;
        baris = rapikan(baris);
        if (baris.empty()) continue;
        int pinjam;
        if (pecah(baris, f, 4) != 4 || !keInt(f[3], pinjam)) {
            catatRusak(pesan, path, no, "format baris salah");
            return BERKAS_RUSAK;
        }
        Anggota g = {f[0], f[1], f[2], pinjam};
        if (!sisipAnggota(d, g)) {
            catatRusak(pesan, path, no, "data anggota tidak valid atau ID ganda");
            return BERKAS_RUSAK;
        }
    }
    return BERKAS_OK;
}

static int muatTransaksi(const string& path, DaftarTransaksi& d, string& pesan) {
    ifstream in;
    int status = bukaBerkas(in, path, HEADER_TRANSAKSI, pesan);
    if (status != BERKAS_OK) return status;
    string baris, f[MAKS_FIELD];
    int no = 1;
    while (getline(in, baris)) {
        ++no;
        baris = rapikan(baris);
        if (baris.empty()) continue;
        int nomor, hp, bp, tp, hk, bk, tk, selesai, denda;
        if (pecah(baris, f, 11) != 11 || !keInt(f[0], nomor) || !keInt(f[3], hp) || !keInt(f[4], bp) ||
            !keInt(f[5], tp) || !keInt(f[6], hk) || !keInt(f[7], bk) || !keInt(f[8], tk) ||
            !keInt(f[9], selesai) || selesai > 1 || !keInt(f[10], denda)) {
            catatRusak(pesan, path, no, "format baris salah");
            return BERKAS_RUSAK;
        }
        Transaksi x = {nomor, f[1], f[2], Tanggal{hp, bp, tp}, Tanggal{hk, bk, tk}, selesai == 1, denda};
        if (!sisipTransaksi(d, x)) {
            catatRusak(pesan, path, no, "data transaksi tidak valid atau nomor tidak berurutan");
            return BERKAS_RUSAK;
        }
    }
    return BERKAS_OK;
}

HasilMuat muatData(const string& awalan, DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, string& pesan) {
    pesan.clear();
    DaftarBuku tb;                       // penampung sementara: daftar asli aman bila berkas rusak
    DaftarAnggota ta;
    DaftarTransaksi tt;
    inisialisasi(tb, KAPASITAS_AWAL);
    inisialisasi(ta, KAPASITAS_AWAL);
    inisialisasi(tt, KAPASITAS_AWAL);

    int r1 = muatBuku(awalan + "buku.txt", tb, pesan);
    int r2 = (r1 != BERKAS_RUSAK) ? muatAnggota(awalan + "anggota.txt", ta, pesan) : BERKAS_RUSAK;
    int r3 = (r2 != BERKAS_RUSAK) ? muatTransaksi(awalan + "transaksi.txt", tt, pesan) : BERKAS_RUSAK;

    if (r1 == BERKAS_RUSAK || r2 == BERKAS_RUSAK || r3 == BERKAS_RUSAK) {
        bebaskan(tb);
        bebaskan(ta);
        bebaskan(tt);
        return MUAT_RUSAK;
    }
    if (r1 == BERKAS_TIDAK_ADA && r2 == BERKAS_TIDAK_ADA && r3 == BERKAS_TIDAK_ADA) {
        bebaskan(tb);
        bebaskan(ta);
        bebaskan(tt);
        return MUAT_BELUM_ADA;
    }
    // Semua valid: ganti isi daftar asli dengan hasil pemuatan (kepemilikan array berpindah).
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
    b = tb;
    a = ta;
    t = tt;
    return MUAT_OK;
}
