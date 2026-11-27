// =====================================================================
//  anggota.cpp  -  F2: Kelola Anggota (array dinamis manual)
// =====================================================================
#include "sipus.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// ---------------------------------------------------------------------
// Fungsi pembantu string
// ---------------------------------------------------------------------
string kapital(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); ++i)
        hasil[i] = static_cast<char>(toupper(static_cast<unsigned char>(hasil[i])));
    return hasil;
}

string rapikan(const string& s) {
    size_t awal = 0;
    while (awal < s.size() && isspace(static_cast<unsigned char>(s[awal]))) ++awal;
    size_t akhir = s.size();
    while (akhir > awal && isspace(static_cast<unsigned char>(s[akhir - 1]))) --akhir;
    return s.substr(awal, akhir - awal);
}

// Format sah: "AG-" diikuti 3 sampai 6 digit angka (AG-001, AG-012, AG-1000, ...)
bool idAnggotaValid(const string& id) {
    if (id.size() < 6 || id.size() > 9) return false;
    if (id.compare(0, 3, "AG-") != 0) return false;
    for (size_t i = 3; i < id.size(); ++i)
        if (!isdigit(static_cast<unsigned char>(id[i]))) return false;
    return true;
}

// Saran ID berikutnya = angka terbesar yang ada + 1, diformat 3 digit.
string idBerikutnya(const DaftarAnggota& a) {
    int maks = 0;
    for (int i = 0; i < a.n; ++i) {
        if (idAnggotaValid(a.data[i].id)) {
            int angka = stoi(a.data[i].id.substr(3));
            if (angka > maks) maks = angka;
        }
    }
    ostringstream os;
    os << "AG-" << setfill('0') << setw(3) << (maks + 1);
    return os.str();
}

// ---------------------------------------------------------------------
// Pengelolaan memori
// ---------------------------------------------------------------------
void inisialisasi(DaftarAnggota& a, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > KAPASITAS_AWAL) kapasitasAwal = KAPASITAS_AWAL;
    a.kapasitas = kapasitasAwal;
    a.n = 0;
    a.data = new Anggota[a.kapasitas]();     // () = nilai awal nol/kosong
}

void bebaskan(DaftarAnggota& a) {
    delete[] a.data;                         // pasangan dari new[]
    a.data = nullptr;                        // cegah dangling pointer
    a.n = 0;
    a.kapasitas = 0;
}

// Pembesaran otomatis: kapasitas x2, salin isi lama, bebaskan array lama.
static void perbesarAnggota(DaftarAnggota& a) {
    int kapBaru = (a.kapasitas > 0) ? a.kapasitas * 2 : KAPASITAS_AWAL;
    Anggota* baru = new Anggota[kapBaru]();
    for (int i = 0; i < a.n; ++i) baru[i] = a.data[i];
    delete[] a.data;
    a.data = baru;
    a.kapasitas = kapBaru;
}

// ---------------------------------------------------------------------
// Pencarian
// ---------------------------------------------------------------------
int cariIndexAnggota(const DaftarAnggota& a, const string& id) {
    for (int i = 0; i < a.n; ++i)
        if (a.data[i].id == id) return i;
    return -1;
}

// Mengembalikan POINTER ke elemen asli sehingga pemanggil dapat mengubah datanya.
Anggota* cariAnggota(DaftarAnggota& a, const string& id) {
    int idx = cariIndexAnggota(a, id);
    return (idx >= 0) ? &a.data[idx] : nullptr;
}

// Penyisipan senyap dengan validasi penuh (dipakai juga saat memuat berkas).
bool sisipAnggota(DaftarAnggota& a, const Anggota& ag) {
    if (!idAnggotaValid(ag.id) || cariIndexAnggota(a, ag.id) >= 0) return false;
    if (rapikan(ag.nama).empty() || rapikan(ag.prodi).empty()) return false;
    if (ag.sedangPinjam < 0 || ag.sedangPinjam > MAKS_PINJAM) return false;
    if (a.data == nullptr || a.n == a.kapasitas) perbesarAnggota(a);
    a.data[a.n] = ag;
    a.n++;
    return true;
}

// ---------------------------------------------------------------------
// Tambah & ubah
// ---------------------------------------------------------------------
bool tambahAnggota(DaftarAnggota& a, const string& id,
                   const string& nama, const string& prodi) {
    if (!idAnggotaValid(id)) {
        cout << "[GAGAL] Format ID tidak valid. Gunakan format AG-001.\n";
        return false;
    }
    if (cariIndexAnggota(a, id) >= 0) {
        cout << "[GAGAL] ID " << id << " sudah terdaftar.\n";
        return false;
    }
    string namaRapi = rapikan(nama);
    string prodiRapi = rapikan(prodi);
    if (namaRapi.empty() || prodiRapi.empty()) {
        cout << "[GAGAL] Nama dan prodi tidak boleh kosong.\n";
        return false;
    }
    Anggota baru = {id, namaRapi, prodiRapi, 0};
    sisipAnggota(a, baru);
    cout << "[OK] Anggota " << id << " (" << namaRapi << ") berhasil ditambahkan.\n";
    return true;
}

bool ubahAnggota(DaftarAnggota& a, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* p = cariAnggota(a, id);
    if (p == nullptr) {
        cout << "[GAGAL] Anggota " << id << " tidak ditemukan.\n";
        return false;
    }
    string nama = rapikan(namaBaru);
    string prodi = rapikan(prodiBaru);
    if (!nama.empty()) p->nama = nama;       // kosong = pertahankan nilai lama
    if (!prodi.empty()) p->prodi = prodi;
    cout << "[OK] Data anggota " << id << " berhasil diubah.\n";
    return true;
}

// ---------------------------------------------------------------------
// Tampilan
// ---------------------------------------------------------------------
void tampilAnggota(const DaftarAnggota& a) {
    if (a.n == 0) {
        cout << "Belum ada data anggota.\n";
        return;
    }
    const int lebar = 4 + 10 + 24 + 28 + 10;
    cout << string(lebar, '-') << "\n";
    cout << left << setw(4) << "No" << setw(10) << "ID" << setw(24) << "Nama"
         << setw(28) << "Prodi" << setw(10) << "Dipinjam" << "\n";
    cout << string(lebar, '-') << "\n";
    for (int i = 0; i < a.n; ++i) {
        cout << left << setw(4) << (i + 1) << setw(10) << a.data[i].id
             << setw(24) << a.data[i].nama << setw(28) << a.data[i].prodi
             << setw(10) << a.data[i].sedangPinjam << "\n";
    }
    cout << string(lebar, '-') << "\n";
    cout << "Total anggota: " << a.n << " (kapasitas array: " << a.kapasitas << ")\n";
}

void tampilDetailAnggota(const Anggota& ag) {
    cout << "ID            : " << ag.id << "\n"
         << "Nama          : " << ag.nama << "\n"
         << "Prodi         : " << ag.prodi << "\n"
         << "Sedang pinjam : " << ag.sedangPinjam << " buku\n";
}
