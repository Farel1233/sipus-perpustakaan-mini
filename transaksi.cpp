// =====================================================================
//  transaksi.cpp  -  F3 Peminjaman, F4 Pengembalian, tanggal, denda,
//                    dan F8 Riwayat transaksi (rekursif)
// =====================================================================
#include "sipus.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// =====================================================================
//  BAGIAN 1 - TANGGAL
// =====================================================================
bool tahunKabisat(int tahun) {
    // Kabisat: habis dibagi 4, kecuali kelipatan 100 (kecuali juga kelipatan 400).
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

int hariDalamBulan(int bulan, int tahun) {
    static const int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > 12) return 0;
    if (bulan == 2 && tahunKabisat(tahun)) return 29;
    return hari[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Mengubah tanggal menjadi "nomor hari" sejak 01/01/0001.
// Selisih dua tanggal = selisih nomor harinya (otomatis benar lintas bulan,
// lintas tahun, dan tahun kabisat).
static int nomorHari(const Tanggal& t) {
    int y = t.tahun - 1;                          // jumlah tahun penuh sebelum tahun ini
    int total = y * 365 + y / 4 - y / 100 + y / 400;   // + hari kabisat yang terlewat
    for (int m = 1; m < t.bulan; ++m)             // bulan penuh sebelum bulan ini
        total += hariDalamBulan(m, t.tahun);
    return total + t.hari;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    if (!tanggalValid(awal) || !tanggalValid(akhir)) return SELISIH_TIDAK_VALID;
    return nomorHari(akhir) - nomorHari(awal);    // negatif bila akhir < awal
}

Tanggal tambahHari(const Tanggal& t, int jumlahHari) {
    Tanggal r = t;
    for (int i = 0; i < jumlahHari; ++i) {
        r.hari++;
        if (r.hari > hariDalamBulan(r.bulan, r.tahun)) {
            r.hari = 1;
            r.bulan++;
            if (r.bulan > 12) {
                r.bulan = 1;
                r.tahun++;
            }
        }
    }
    return r;
}

string formatTanggal(const Tanggal& t) {
    if (t.hari == 0 && t.bulan == 0 && t.tahun == 0) return "-";
    ostringstream os;
    os << setfill('0') << setw(2) << t.hari << "/" << setw(2) << t.bulan << "/"
       << setw(4) << t.tahun;
    return os.str();
}

string formatRupiah(int nilai) {
    string angka = to_string(nilai < 0 ? -nilai : nilai);
    string hasil;
    int hitung = 0;
    for (int i = static_cast<int>(angka.size()) - 1; i >= 0; --i) {
        hasil.insert(hasil.begin(), angka[static_cast<size_t>(i)]);
        if (++hitung % 3 == 0 && i > 0) hasil.insert(hasil.begin(), '.');
    }
    return string(nilai < 0 ? "-Rp" : "Rp") + hasil;
}

// =====================================================================
//  BAGIAN 2 - DENDA
// =====================================================================
int hitungTerlambat(int lamaPinjam) {
    int terlambat = lamaPinjam - BATAS_HARI;
    if (terlambat < 0) terlambat = 0;
    return terlambat;
}

int hitungDenda(int lamaPinjam) {
    return hitungTerlambat(lamaPinjam) * DENDA_HARIAN;
}

// Fungsi dengan parameter KELUARAN: tiga hasil dikembalikan lewat reference.
bool hitungPengembalian(const Tanggal& pinjam, const Tanggal& kembali,
                        int& lama, int& terlambat, int& denda) {
    int selisih = selisihHari(pinjam, kembali);
    if (selisih == SELISIH_TIDAK_VALID || selisih < 0) return false;
    lama = selisih;
    terlambat = hitungTerlambat(lama);
    denda = hitungDenda(lama);
    return true;
}

// Versi const dari cariKode() milik Modul Buku (cariKode menerima DaftarBuku non-const,
// sedangkan isiRekap() hanya boleh membaca).
const Buku* cariKodeBaca(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

// Buku yang masih dipinjam tidak boleh dihapus (aturan bisnis). Modul A memanggil ini
// sebelum hapusBuku().
bool bukuMasihDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; ++i)
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) return true;
    return false;
}

// =====================================================================
//  BAGIAN 3 - ARRAY DINAMIS TRANSAKSI
// =====================================================================
void inisialisasi(DaftarTransaksi& t, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    t.kapasitas = kapasitasAwal;
    t.n = 0;
    t.data = new Transaksi[t.kapasitas]();
}

void bebaskan(DaftarTransaksi& t) {
    delete[] t.data;
    t.data = nullptr;
    t.n = 0;
    t.kapasitas = 0;
}

static void perbesarTransaksi(DaftarTransaksi& t) {
    int kapBaru = (t.kapasitas > 0) ? t.kapasitas * 2 : KAPASITAS_AWAL;
    Transaksi* baru = new Transaksi[kapBaru]();
    for (int i = 0; i < t.n; ++i) baru[i] = t.data[i];
    delete[] t.data;
    t.data = baru;
    t.kapasitas = kapBaru;
}

int cariTransaksi(const DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; ++i)
        if (t.data[i].nomor == nomor) return i;
    return -1;
}

// Penyisipan senyap + validasi (dipakai saat memuat berkas). Nomor harus berurutan
// (indeks + 1) agar aturan "nomor = n + 1" tetap menjamin keunikan.
bool sisipTransaksi(DaftarTransaksi& t, const Transaksi& tr) {
    if (tr.nomor != t.n + 1) return false;
    if (!idAnggotaValid(tr.idAnggota) || !kodeBukuValid(tr.kodeBuku)) return false;
    if (!tanggalValid(tr.tglPinjam) || tr.denda < 0) return false;
    if (tr.selesai) {
        int lama = selisihHari(tr.tglPinjam, tr.tglKembali);
        if (lama == SELISIH_TIDAK_VALID || lama < 0) return false;
    } else {
        if (tr.tglKembali.hari != 0 || tr.tglKembali.bulan != 0 || tr.tglKembali.tahun != 0) return false;
        if (tr.denda != 0) return false;
    }
    if (t.data == nullptr || t.n == t.kapasitas) perbesarTransaksi(t);
    t.data[t.n] = tr;
    t.n++;
    return true;
}

// =====================================================================
//  BAGIAN 4 - F3 PEMINJAMAN
// =====================================================================
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) {
        cout << "[GAGAL] Tanggal peminjaman tidak valid.\n";
        return false;
    }
    // Aturan 1: anggota harus ada. Pointer dipakai agar perubahan tersimpan langsung.
    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) {
        cout << "[GAGAL] Anggota " << idAg << " tidak ditemukan.\n";
        return false;
    }
    // Aturan 2: buku harus ada.
    Buku* bk = cariKode(b, kodeBk);            // pointer ke record buku (nullptr bila tidak ada)
    if (bk == nullptr) {
        cout << "[GAGAL] Buku " << kodeBk << " tidak ditemukan.\n";
        return false;
    }
    // Aturan 3: stok harus > 0.
    if (bk->stok <= 0) {
        cout << "[GAGAL] Stok buku " << kodeBk << " habis.\n";
        return false;
    }
    // Aturan 4: maksimal 3 buku bersamaan.
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        cout << "[GAGAL] Anggota " << idAg << " sudah meminjam " << MAKS_PINJAM
             << " buku (batas maksimal).\n";
        return false;
    }

    // Semua validasi lolos -> baru mengubah data.
    if (t.data == nullptr || t.n == t.kapasitas) perbesarTransaksi(t);

    Transaksi& tr = t.data[t.n];
    tr.nomor = t.n + 1;                  // Aturan 5: unik (transaksi tidak pernah dihapus)
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = Tanggal{0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;
    t.n++;                               // Aturan 9: tersimpan di array dinamis

    bk->stok--;                          // Aturan 6
    ag->sedangPinjam++;                  // Aturan 7
    bk->totalDipinjam++;                 // Aturan 8

    Tanggal batas = tambahHari(tgl, BATAS_HARI);   // Aturan 10
    cout << "[OK] Peminjaman berhasil.\n"
         << "     No. transaksi : " << tr.nomor << "\n"
         << "     Anggota       : " << idAg << "\n"
         << "     Buku          : " << kodeBk << "\n"
         << "     Tgl pinjam    : " << formatTanggal(tgl) << "\n"
         << "     Batas kembali : " << formatTanggal(batas) << " (" << BATAS_HARI << " hari)\n";
    return true;
}

// =====================================================================
//  BAGIAN 5 - F4 PENGEMBALIAN
// =====================================================================
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    int idx = cariTransaksi(t, nomor);
    if (idx < 0) {
        cout << "[GAGAL] Transaksi nomor " << nomor << " tidak ditemukan.\n";
        return false;
    }
    Transaksi& tr = t.data[idx];
    if (tr.selesai) {
        cout << "[GAGAL] Transaksi " << nomor << " sudah selesai (tidak bisa dikembalikan dua kali).\n";
        return false;
    }
    if (!tanggalValid(tgl)) {
        cout << "[GAGAL] Tanggal pengembalian tidak valid.\n";
        return false;
    }
    int lama = 0, terlambat = 0, denda = 0;       // diisi lewat parameter keluaran
    if (!hitungPengembalian(tr.tglPinjam, tgl, lama, terlambat, denda)) {
        cout << "[GAGAL] Tanggal pengembalian tidak boleh sebelum tanggal peminjaman ("
             << formatTanggal(tr.tglPinjam) << ").\n";
        return false;
    }
    // Pastikan buku & anggota masih ada SEBELUM mengubah apa pun.
    Buku* bk = cariKode(b, tr.kodeBuku);
    Anggota* ag = cariAnggota(a, tr.idAnggota);
    if (bk == nullptr || ag == nullptr) {
        cout << "[GAGAL] Data buku/anggota untuk transaksi ini tidak ditemukan.\n";
        return false;
    }

    bk->stok++;                          // Aturan 4
    ag->sedangPinjam--;                  // Aturan 5
    tr.selesai = true;                   // Aturan 6
    tr.tglKembali = tgl;                 // Aturan 7
    tr.denda = denda;

    cout << "[OK] Pengembalian berhasil.\n"
         << "     Tgl pinjam    : " << formatTanggal(tr.tglPinjam) << "\n"
         << "     Tgl kembali   : " << formatTanggal(tgl) << "\n"
         << "     Lama pinjam   : " << lama << " hari\n"
         << "     Batas pinjam  : " << BATAS_HARI << " hari\n"
         << "     Keterlambatan : " << terlambat << " hari\n";
    if (denda == 0)
        cout << "     Denda         : Rp0 (tepat waktu)\n";
    else
        cout << "     Total denda   : " << formatRupiah(denda) << "\n";
    return true;
}

// =====================================================================
//  BAGIAN 6 - F8 RIWAYAT TRANSAKSI (REKURSIF)
// =====================================================================
static void cetakBarisTransaksi(const Transaksi& tr) {
    cout << left << setw(8) << tr.nomor << setw(10) << tr.idAnggota << setw(10) << tr.kodeBuku
         << setw(13) << formatTanggal(tr.tglPinjam) << setw(13) << formatTanggal(tr.tglKembali)
         << setw(10) << (tr.selesai ? "Selesai" : "Dipinjam")
         << formatRupiah(tr.denda) << "\n";
}

// Menghitung transaksi milik idAg dari indeks idx sampai akhir.
//   Base case     : idx >= n  -> 0
//   Recursive case: (cocok ? 1 : 0) + hitung(idx + 1)
int hitungTransaksiAnggota(const DaftarTransaksi& t, const string& idAg, int idx) {
    if (idx >= t.n) return 0;
    int cocok = (t.data[idx].idAnggota == idAg) ? 1 : 0;
    return cocok + hitungTransaksiAnggota(t, idAg, idx + 1);
}

// Menelusuri array dari indeks idx; mencetak baris yang cocok dan mengembalikan
// jumlah baris yang tercetak.
int tampilRiwayatRekursif(const DaftarTransaksi& t, const string& idAg, int idx) {
    if (idx >= t.n) return 0;                       // base case: array habis
    int tercetak = 0;
    if (t.data[idx].idAnggota == idAg) {
        cetakBarisTransaksi(t.data[idx]);
        tercetak = 1;
    }
    return tercetak + tampilRiwayatRekursif(t, idAg, idx + 1);
}

void tampilRiwayat(const DaftarTransaksi& t, const string& idAg) {
    int jumlah = hitungTransaksiAnggota(t, idAg, 0);
    if (jumlah == 0) {
        cout << "Anggota " << idAg << " belum memiliki transaksi.\n";
        return;
    }
    const int lebar = 8 + 10 + 10 + 13 + 13 + 10 + 10;
    cout << "Riwayat transaksi anggota " << idAg << ":\n";
    cout << string(lebar, '-') << "\n";
    cout << left << setw(8) << "No.Trx" << setw(10) << "ID" << setw(10) << "Kode"
         << setw(13) << "Tgl Pinjam" << setw(13) << "Tgl Kembali" << setw(10) << "Status"
         << "Denda\n";
    cout << string(lebar, '-') << "\n";
    tampilRiwayatRekursif(t, idAg, 0);
    cout << string(lebar, '-') << "\n";
    cout << "Jumlah transaksi: " << jumlah << "\n";
}
