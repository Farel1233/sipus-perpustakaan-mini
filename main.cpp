// =====================================================================
//  main.cpp  -  Menu SiPus (submenu Mahasiswa B) dan integrasi modul
// =====================================================================
#include "sipus.h"

#include <iostream>
#include <sstream>

using namespace std;

const int PILIHAN_TIDAK_VALID = -1;
const int PILIHAN_EOF = -2;            // input habis (Ctrl+D / pipe selesai)

// ---------------------------------------------------------------------
// Pembaca input yang aman: tidak crash walau input salah / kosong.
// ---------------------------------------------------------------------
static bool bacaTeks(const string& prompt, string& hasil) {
    cout << prompt;
    if (!getline(cin, hasil)) return false;
    hasil = rapikan(hasil);
    return true;
}

static int bacaPilihan(const string& prompt) {
    string baris;
    if (!bacaTeks(prompt, baris)) return PILIHAN_EOF;
    istringstream in(baris);
    int nilai;
    string sisa;
    if (!(in >> nilai) || (in >> sisa)) return PILIHAN_TIDAK_VALID;
    return nilai;
}

// Menerima "dd/mm/yyyy", "dd-mm-yyyy", atau "dd mm yyyy".
static bool bacaTanggal(const string& prompt, Tanggal& tgl) {
    string baris;
    if (!bacaTeks(prompt, baris)) return false;
    for (size_t i = 0; i < baris.size(); ++i)
        if (baris[i] == '/' || baris[i] == '-') baris[i] = ' ';
    istringstream in(baris);
    string sisa;
    if (!(in >> tgl.hari >> tgl.bulan >> tgl.tahun) || (in >> sisa)) {
        cout << "[GAGAL] Format tanggal salah. Contoh: 03/11/2026\n";
        return false;
    }
    if (!tanggalValid(tgl)) {
        cout << "[GAGAL] Tanggal tidak sah.\n";
        return false;
    }
    return true;
}

static void pesanTidakValid() {
    cout << "Pilihan tidak valid, silakan coba lagi.\n";
}

// ---------------------------------------------------------------------
// Submenu 1: Kelola Anggota
// ---------------------------------------------------------------------
static void menuAnggota(DaftarAnggota& a) {
    while (true) {
        cout << "\n========== KELOLA ANGGOTA ==========\n"
             << "1. Tambah Anggota\n"
             << "2. Ubah Anggota\n"
             << "3. Tampilkan Anggota\n"
             << "4. Cari Anggota\n"
             << "0. Kembali\n"
             << "====================================\n";
        int pilih = bacaPilihan("Masukkan pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) return;

        string id, nama, prodi;
        switch (pilih) {
        case 1: {
            string saran = idBerikutnya(a);
            if (!bacaTeks("ID anggota (Enter = " + saran + "): ", id)) return;
            id = id.empty() ? saran : kapital(id);
            if (!bacaTeks("Nama   : ", nama)) return;
            if (!bacaTeks("Prodi  : ", prodi)) return;
            tambahAnggota(a, id, nama, prodi);
            break;
        }
        case 2:
            if (!bacaTeks("ID anggota yang diubah: ", id)) return;
            id = kapital(id);
            if (cariIndexAnggota(a, id) < 0) {
                cout << "[GAGAL] Anggota " << id << " tidak ditemukan.\n";
                break;
            }
            if (!bacaTeks("Nama baru  (Enter = tidak diubah): ", nama)) return;
            if (!bacaTeks("Prodi baru (Enter = tidak diubah): ", prodi)) return;
            ubahAnggota(a, id, nama, prodi);
            break;
        case 3:
            tampilAnggota(a);
            break;
        case 4: {
            if (!bacaTeks("ID anggota yang dicari: ", id)) return;
            Anggota* p = cariAnggota(a, kapital(id));
            if (p == nullptr) cout << "Anggota tidak ditemukan.\n";
            else tampilDetailAnggota(*p);
            break;
        }
        default:
            pesanTidakValid();
        }
    }
}

// ---------------------------------------------------------------------
// Menu 2, 3, 4, 5, 6
// ---------------------------------------------------------------------
static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    string idAg, kode;
    Tanggal tgl = {0, 0, 0};
    cout << "\n--- Daftar buku ---\n";
    tampilBuku(b);
    if (!bacaTeks("ID anggota   : ", idAg)) return;
    if (!bacaTeks("Kode buku    : ", kode)) return;
    if (!bacaTanggal("Tanggal pinjam (dd/mm/yyyy): ", tgl)) return;
    pinjamBuku(t, b, a, kapital(idAg), kapital(kode), tgl);
}

static void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    Tanggal tgl = {0, 0, 0};
    int nomor = bacaPilihan("Nomor transaksi: ");
    if (nomor == PILIHAN_EOF) return;
    if (nomor == PILIHAN_TIDAK_VALID) {
        cout << "[GAGAL] Nomor transaksi harus berupa angka.\n";
        return;
    }
    if (!bacaTanggal("Tanggal kembali (dd/mm/yyyy): ", tgl)) return;
    kembalikanBuku(t, b, a, nomor, tgl);
}

static void menuRiwayat(const DaftarTransaksi& t, const DaftarAnggota& a) {
    string idAg;
    if (!bacaTeks("ID anggota: ", idAg)) return;
    idAg = kapital(idAg);
    if (cariIndexAnggota(a, idAg) < 0) {
        cout << "[GAGAL] Anggota " << idAg << " tidak ditemukan.\n";
        return;
    }
    tampilRiwayat(t, idAg);
}

static void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    int tahun = bacaPilihan("Tahun laporan (contoh 2026, 0 = semua tahun): ");
    if (tahun == PILIHAN_EOF) return;
    if (tahun != TAHUN_SEMUA && (tahun < 1900 || tahun > 9999)) {
        cout << "[GAGAL] Tahun tidak valid.\n";
        return;
    }
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekapTahun(t, b, tahun, rekap);
    if (tahun == TAHUN_SEMUA) cout << "\nLAPORAN PEMINJAMAN - SEMUA TAHUN\n";
    else cout << "\nLAPORAN PEMINJAMAN TAHUN " << tahun << "\n";
    tampilRekap(rekap, NAMA_KATEGORI);
}

static void menuTotalDenda(const DaftarTransaksi& t) {
    int total = totalDendaRekursif(t.data, t.n);
    cout << "Total seluruh denda: " << formatRupiah(total) << " (dari " << t.n
         << " transaksi)\n";
    string jawab;
    if (!bacaTeks("Tampilkan jejak call stack rekursi? (y/n): ", jawab)) return;
    if (jawab == "y" || jawab == "Y") totalDendaTrace(t.data, t.n, 0);
}

// ---------------------------------------------------------------------
// Program utama
// ---------------------------------------------------------------------
int main() {
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    DaftarBuku buku;

    inisialisasi(buku, 4);        // kapasitas awal kecil agar pembesaran teruji
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);
    isiBukuContoh(buku);          // DEMO: hapus saat memakai Modul Buku asli

    while (true) {
        cout << "\n=========================================\n"
             << "       SiPus - PERPUSTAKAAN MINI\n"
             << "=========================================\n"
             << "1. Kelola Anggota\n"
             << "2. Peminjaman Buku\n"
             << "3. Pengembalian Buku\n"
             << "4. Riwayat Transaksi\n"
             << "5. Laporan Bulanan\n"
             << "6. Total Denda\n"
             << "0. Keluar\n"
             << "=========================================\n";
        int pilih = bacaPilihan("Masukkan pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) break;

        switch (pilih) {
        case 1: menuAnggota(anggota); break;
        case 2: menuPinjam(transaksi, buku, anggota); break;
        case 3: menuKembali(transaksi, buku, anggota); break;
        case 4: menuRiwayat(transaksi, anggota); break;
        case 5: menuLaporan(transaksi, buku); break;
        case 6: menuTotalDenda(transaksi); break;
        default: pesanTidakValid();
        }
    }

    // Bebaskan semua memori dinamis sebelum keluar.
    bebaskan(transaksi);
    bebaskan(anggota);
    bebaskan(buku);
    cout << "\nTerima kasih. Sampai jumpa!\n";
    return 0;
}
