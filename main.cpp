// =====================================================================
//  main.cpp  -  Menu utama SiPus (integrasi Modul A dan Modul B)
//  Jalankan dengan opsi --demo untuk memuat 5 buku contoh.
//  Data dimuat otomatis dari berkas data_*.txt saat mulai dan disimpan saat keluar.
// =====================================================================
#include "sipus.h"

#include <iomanip>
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

// Membaca satu bilangan bulat >= 0. -1 = bukan angka, -2 = input habis.
static int bacaPilihan(const string& prompt) {
    string baris;
    if (!bacaTeks(prompt, baris)) return PILIHAN_EOF;
    istringstream in(baris);
    int nilai;
    string sisa;
    if (!(in >> nilai) || (in >> sisa) || nilai < 0) return PILIHAN_TIDAK_VALID;
    return nilai;
}

// Angka opsional untuk menu ubah: Enter = TIDAK_DIUBAH. valid=false bila bukan angka.
// Return false hanya bila input habis (EOF).
static bool bacaAngkaOpsional(const string& prompt, int& hasil, bool& valid) {
    string baris;
    if (!bacaTeks(prompt, baris)) return false;
    valid = true;
    if (baris.empty()) {
        hasil = TIDAK_DIUBAH;
        return true;
    }
    istringstream in(baris);
    string sisa;
    if (!(in >> hasil) || (in >> sisa) || hasil < 0) valid = false;
    return true;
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

static void tampilDaftarKategori() {
    for (int k = 0; k < JML_KATEGORI; ++k) cout << "   " << (k + 1) << ". " << NAMA_KATEGORI[k] << "\n";
}

// ---------------------------------------------------------------------
// Menu 1: Kelola Buku (F1)
// ---------------------------------------------------------------------
static void menuBuku(DaftarBuku& b, const DaftarTransaksi& t) {
    while (true) {
        cout << "\n=========== KELOLA BUKU ============\n"
             << "1. Tambah Buku\n"
             << "2. Ubah Buku\n"
             << "3. Hapus Buku\n"
             << "4. Tampilkan Buku\n"
             << "0. Kembali\n"
             << "====================================\n";
        int pilih = bacaPilihan("Masukkan pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) return;

        string kode, judul, penulis;
        switch (pilih) {
        case 1: {
            string saran = kodeBukuBerikutnya(b);
            if (!bacaTeks("Kode buku (Enter = " + saran + "): ", kode)) return;
            kode = kode.empty() ? saran : kapital(kode);
            if (!bacaTeks("Judul   : ", judul)) return;
            if (!bacaTeks("Penulis : ", penulis)) return;
            tampilDaftarKategori();
            int kat = bacaPilihan("Kategori (1-5): ");
            if (kat == PILIHAN_EOF) return;
            int tahun = bacaPilihan("Tahun terbit : ");
            if (tahun == PILIHAN_EOF) return;
            int stok = bacaPilihan("Stok         : ");
            if (stok == PILIHAN_EOF) return;

            // Nilai tidak valid diberi angka mustahil agar alasanTolakBuku() menolaknya.
            Buku baru = {kode, judul, penulis, (kat >= 1 && kat <= JML_KATEGORI) ? kat - 1 : -1,
                         tahun, stok, 0};
            string alasan = alasanTolakBuku(b, baru);
            if (!alasan.empty()) {
                cout << "[GAGAL] " << alasan << "\n";
            } else if (tambahBuku(b, baru)) {
                cout << "[OK] Buku " << kode << " berhasil ditambahkan.\n";
            }
            break;
        }
        case 2: {
            if (!bacaTeks("Kode buku yang diubah: ", kode)) return;
            kode = kapital(kode);
            Buku* p = cariKode(b, kode);
            if (p == nullptr) {
                cout << "[GAGAL] Buku " << kode << " tidak ditemukan.\n";
                break;
            }
            tampilDetailBuku(*p);
            cout << "(Tekan Enter untuk mempertahankan nilai lama)\n";
            if (!bacaTeks("Judul baru   : ", judul)) return;
            if (!bacaTeks("Penulis baru : ", penulis)) return;
            tampilDaftarKategori();
            int kat = 0, tahun = 0, stok = 0;
            bool vKat = true, vTahun = true, vStok = true;
            if (!bacaAngkaOpsional("Kategori baru (1-5): ", kat, vKat)) return;
            if (!bacaAngkaOpsional("Tahun baru  : ", tahun, vTahun)) return;
            if (!bacaAngkaOpsional("Stok baru   : ", stok, vStok)) return;
            if (!vKat || !vTahun || !vStok || (kat != TIDAK_DIUBAH && (kat < 1 || kat > JML_KATEGORI))) {
                cout << "[GAGAL] Input angka tidak valid. Tidak ada data yang diubah.\n";
                break;
            }
            if (kat != TIDAK_DIUBAH) kat--;       // tampilan 1-5 -> indeks 0-4
            if (ubahBuku(b, kode, judul, penulis, kat, tahun, stok))
                cout << "[OK] Data buku " << kode << " berhasil diubah.\n";
            else
                cout << "[GAGAL] Nilai tahun/stok tidak valid. Tidak ada data yang diubah.\n";
            break;
        }
        case 3:
            if (!bacaTeks("Kode buku yang dihapus: ", kode)) return;
            kode = kapital(kode);
            if (cariKode(b, kode) == nullptr)
                cout << "[GAGAL] Buku " << kode << " tidak ditemukan.\n";
            else if (bukuMasihDipinjam(t, kode))
                cout << "[GAGAL] Buku " << kode << " masih dipinjam, tidak boleh dihapus.\n";
            else if (hapusBuku(b, kode))
                cout << "[OK] Buku " << kode << " berhasil dihapus.\n";
            break;
        case 4:
            tampilBuku(b);
            break;
        default:
            pesanTidakValid();
        }
    }
}

// ---------------------------------------------------------------------
// Menu 3: Daftar Buku + pengurutan (F6)
// ---------------------------------------------------------------------
static void menuDaftarBuku(DaftarBuku& b) {
    while (true) {
        cout << "\n============ DAFTAR BUKU ===========\n"
             << "1. Tampilkan (urutan saat ini)\n"
             << "2. Urutkan berdasarkan kode\n"
             << "3. Urutkan berdasarkan judul\n"
             << "4. Urutkan berdasarkan jumlah dipinjam\n"
             << "0. Kembali\n"
             << "====================================\n";
        int pilih = bacaPilihan("Masukkan pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) return;
        switch (pilih) {
        case 1: tampilBuku(b); break;
        case 2: urutkanKode(b); cout << "[OK] Diurutkan menurut kode.\n"; tampilBuku(b); break;
        case 3: urutkanJudul(b); cout << "[OK] Diurutkan menurut judul.\n"; tampilBuku(b); break;
        case 4: urutkanDipinjam(b); cout << "[OK] Diurutkan menurut jumlah dipinjam (terbanyak dulu).\n"; tampilBuku(b); break;
        default: pesanTidakValid();
        }
    }
}

// ---------------------------------------------------------------------
// Menu 6: Cari Buku (F5)
// ---------------------------------------------------------------------
static void menuCariBuku(DaftarBuku& b) {
    while (true) {
        cout << "\n============= CARI BUKU ============\n"
             << "1. Cari berdasarkan potongan judul\n"
             << "2. Cari berdasarkan kode (binary search)\n"
             << "0. Kembali\n"
             << "====================================\n";
        int pilih = bacaPilihan("Masukkan pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) return;
        string kata;
        switch (pilih) {
        case 1:
            if (!bacaTeks("Kata kunci judul: ", kata)) return;
            if (kata.empty()) cout << "[GAGAL] Kata kunci tidak boleh kosong.\n";
            else cariJudul(b, kata);
            break;
        case 2: {
            if (!bacaTeks("Kode buku: ", kata)) return;
            kata = kapital(kata);
            urutkanKode(b);                    // syarat binary search: array terurut menurut kode
            int pos = binarySearchKode(b.data, 0, b.n - 1, kata);
            if (pos < 0) cout << "Buku dengan kode " << kata << " tidak ditemukan.\n";
            else tampilDetailBuku(b.data[pos]);
            break;
        }
        default:
            pesanTidakValid();
        }
    }
}

// ---------------------------------------------------------------------
// Menu 2: Kelola Anggota (F2)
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
// Menu 4, 5, 7, 8, 9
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
    if (tahun == PILIHAN_TIDAK_VALID || (tahun != TAHUN_SEMUA && (tahun < 1900 || tahun > 9999))) {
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

// Menu 10: simpan data ke berkas
static void menuSimpan(const DaftarBuku& b, const DaftarAnggota& a, const DaftarTransaksi& t,
                       bool boleh) {
    if (!boleh) {
        cout << "[GAGAL] Penyimpanan dinonaktifkan karena berkas data lama rusak (lihat pesan saat program mulai).\n";
        return;
    }
    if (simpanData(AWALAN_DATA, b, a, t))
        cout << "[OK] Data disimpan: " << b.n << " buku, " << a.n << " anggota, " << t.n << " transaksi.\n";
    else
        cout << "[GAGAL] Data tidak dapat disimpan (periksa izin tulis folder).\n";
}

// ---------------------------------------------------------------------
// Program utama
// ---------------------------------------------------------------------
int main(int argc, char* argv[]) {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 4);        // kapasitas awal kecil agar pembesaran teruji
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    // Muat data tersimpan. Bila berkas rusak, penyimpanan dimatikan agar berkas lama tidak tertimpa.
    bool bolehSimpan = true;
    string pesan;
    HasilMuat hasilMuat = muatData(AWALAN_DATA, buku, anggota, transaksi, pesan);
    if (hasilMuat == MUAT_OK) {
        cout << "[OK] Data dimuat dari berkas: " << buku.n << " buku, " << anggota.n
             << " anggota, " << transaksi.n << " transaksi.\n";
    } else if (hasilMuat == MUAT_RUSAK) {
        bolehSimpan = false;
        cout << "[PERINGATAN] Berkas data rusak -> " << pesan << "\n"
             << "Program mulai dengan data kosong. Penyimpanan dimatikan agar berkas lama tidak\n"
             << "tertimpa; perbaiki atau hapus berkas data_*.txt lalu jalankan ulang.\n";
    }

    if (argc > 1 && string(argv[1]) == "--demo") isiBukuContoh(buku);

    while (true) {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << left << setw(26) << "1. Kelola Buku"      << "6. Cari Buku\n"
             << left << setw(26) << "2. Kelola Anggota"   << "7. Laporan Bulanan\n"
             << left << setw(26) << "3. Daftar Buku"      << "8. Riwayat Transaksi\n"
             << left << setw(26) << "4. Pinjam Buku"      << "9. Total Denda\n"
             << left << setw(26) << "5. Kembalikan Buku"  << "10. Simpan Data\n"
             << "0. Keluar\n"
             << "====================================\n";
        int pilih = bacaPilihan("Pilihan: ");
        if (pilih == 0 || pilih == PILIHAN_EOF) break;

        switch (pilih) {
        case 1: menuBuku(buku, transaksi); break;
        case 2: menuAnggota(anggota); break;
        case 3: menuDaftarBuku(buku); break;
        case 4: menuPinjam(transaksi, buku, anggota); break;
        case 5: menuKembali(transaksi, buku, anggota); break;
        case 6: menuCariBuku(buku); break;
        case 7: menuLaporan(transaksi, buku); break;
        case 8: menuRiwayat(transaksi, anggota); break;
        case 9: menuTotalDenda(transaksi); break;
        case 10: menuSimpan(buku, anggota, transaksi, bolehSimpan); break;
        default: pesanTidakValid();
        }
    }

    // Simpan otomatis saat keluar.
    if (bolehSimpan) {
        if (simpanData(AWALAN_DATA, buku, anggota, transaksi)) cout << "\n[OK] Data tersimpan ke berkas.";
        else cout << "\n[GAGAL] Data tidak dapat disimpan.";
    }

    // Bebaskan semua memori dinamis sebelum keluar.
    bebaskan(transaksi);
    bebaskan(anggota);
    bebaskan(buku);
    cout << "\nTerima kasih. Sampai jumpa!\n";
    return 0;
}
