// =====================================================================
//  sipus.h  -  SiPus: Sistem Peminjaman Perpustakaan Mini
//  Modul Buku (Mahasiswa A) : F1, F5, F6      -> buku.cpp
//  Modul B (Mahasiswa B)    : F2, F3, F4, F7, F8 -> anggota.cpp, transaksi.cpp, laporan.cpp
//
//  Berisi: konstanta, struct, dan deklarasi SEMUA fungsi.
// =====================================================================
#ifndef SIPUS_H
#define SIPUS_H

#include <climits>
#include <string>

using namespace std;   // sesuai kerangka sipus.h pada dokumen tugas

// ---------------------------------------------------------------------
// KONSTANTA
// ---------------------------------------------------------------------
const int KAPASITAS_AWAL      = 4;        // kapasitas awal semua array dinamis (maks 4)
const int MAKS_PINJAM         = 3;        // maksimal buku dipinjam bersamaan per anggota
const int BATAS_HARI          = 7;        // lama peminjaman tanpa denda
const int DENDA_HARIAN        = 1000;     // Rp1.000 per hari keterlambatan
const int JML_KATEGORI        = 5;        // baris array rekap
const int JML_BULAN           = 12;       // kolom array rekap
const int TAHUN_SEMUA         = 0;        // nilai khusus: jangan filter tahun
const int SELISIH_TIDAK_VALID = INT_MIN;  // hasil selisihHari() bila tanggal tidak sah

// Nama kategori buku (indeks 0..4  <->  kategori 1..5). Didefinisikan di laporan.cpp.
extern const string NAMA_KATEGORI[JML_KATEGORI];

// ---------------------------------------------------------------------
// STRUCT (sesuai spesifikasi)
// ---------------------------------------------------------------------
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Anggota {
    string id;          // format AG-001, AG-002, ...
    string nama;
    string prodi;
    int sedangPinjam;   // jumlah buku yang sedang dipinjam (0..MAKS_PINJAM)
};

struct DaftarAnggota {
    Anggota* data;      // array dinamis (new[] / delete[])
    int n;              // jumlah elemen terpakai
    int kapasitas;      // ukuran array yang dialokasikan
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; // {0,0,0} selama belum dikembalikan
    bool selesai;       // false = Dipinjam, true = Selesai
    int denda;          // 0 selama belum selesai
};

struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// ---------------------------------------------------------------------
// MODUL BUKU (Mahasiswa A)  -- struct & prototipe PERSIS seperti kerangka
// sipus.h pada dokumen tugas. Implementasi: buku.cpp.
// ---------------------------------------------------------------------
struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int kategori;         // 0..JML_KATEGORI-1 (0=Pemrograman 1=Basis Data 2=Jaringan 3=Matematika 4=Umum)
    int tahun;
    int stok;             // eksemplar tersedia
    int totalDipinjam;    // untuk statistik
};

struct DaftarBuku {
    Buku* data;
    int n, kapasitas;
};

void  inisialisasi(DaftarBuku& d, int kapasitasAwal);
void  bebaskan(DaftarBuku& d);
bool  tambahBuku(DaftarBuku& d, const Buku& b);
bool  hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);        // nullptr bila tidak ada
void  cariJudul(const DaftarBuku& d, const string& kata);
void  urutkanKode(DaftarBuku& d);
int   binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);

// ---- Tambahan Modul A (F1 dan F6 lengkap) ----
const int TIDAK_DIUBAH = -1;                              // nilai "jangan ubah" pada ubahBuku()
enum KriteriaUrut { URUT_KODE, URUT_JUDUL, URUT_DIPINJAM };

bool   kodeBukuValid(const string& kode);                 // format BK-001
string kodeBukuBerikutnya(const DaftarBuku& d);           // saran kode otomatis
string alasanTolakBuku(const DaftarBuku& d, const Buku& b);   // "" bila data layak ditambahkan
bool   ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
                const string& penulis, int kategori, int tahun, int stok);  // string kosong / TIDAK_DIUBAH = tetap
void   urutkan(DaftarBuku& d, KriteriaUrut kriteria);     // selection sort manual (bukan std::sort)
void   urutkanJudul(DaftarBuku& d);
void   urutkanDipinjam(DaftarBuku& d);                    // terbanyak dipinjam lebih dulu
void   tampilBuku(const DaftarBuku& d);                   // tabel
void   tampilDetailBuku(const Buku& b);
void   isiBukuContoh(DaftarBuku& d);                      // data demo (opsi --demo)

// ---------------------------------------------------------------------
// F2 - ANGGOTA  (anggota.cpp)
// ---------------------------------------------------------------------
string kapital(const string& s);                          // "ag-001" -> "AG-001"
string rapikan(const string& s);                          // buang spasi awal/akhir
bool   idAnggotaValid(const string& id);                  // cek format AG-xxx
string idBerikutnya(const DaftarAnggota& a);              // saran ID otomatis

void inisialisasi(DaftarAnggota& a, int kapasitasAwal = KAPASITAS_AWAL);   // overload
void bebaskan(DaftarAnggota& a);                                           // overload
int  cariIndexAnggota(const DaftarAnggota& a, const string& id);   // indeks, atau -1
Anggota* cariAnggota(DaftarAnggota& a, const string& id);          // pointer, atau nullptr
bool tambahAnggota(DaftarAnggota& a, const string& id,
                   const string& nama, const string& prodi);
bool ubahAnggota(DaftarAnggota& a, const string& id,
                 const string& namaBaru, const string& prodiBaru); // string kosong = tidak diubah
void tampilAnggota(const DaftarAnggota& a);
void tampilDetailAnggota(const Anggota& ag);

// ---------------------------------------------------------------------
// TANGGAL, DENDA, TRANSAKSI  (transaksi.cpp)
// ---------------------------------------------------------------------
bool   tahunKabisat(int tahun);
int    hariDalamBulan(int bulan, int tahun);
bool   tanggalValid(const Tanggal& t);
int    selisihHari(const Tanggal& awal, const Tanggal& akhir);   // SELISIH_TIDAK_VALID bila tidak sah
Tanggal tambahHari(const Tanggal& t, int jumlahHari);
string formatTanggal(const Tanggal& t);                   // dd/mm/yyyy
string formatRupiah(int nilai);                           // Rp3.000

int hitungTerlambat(int lamaPinjam);                      // hari terlambat (>= 0)
int hitungDenda(int lamaPinjam);                          // rupiah
// Parameter KELUARAN (lama, terlambat, denda) sesuai konsep F4 pada dokumen tugas.
// false bila tanggal tidak sah atau kembali < pinjam.
bool hitungPengembalian(const Tanggal& pinjam, const Tanggal& kembali,
                        int& lama, int& terlambat, int& denda);
const Buku* cariKodeBaca(const DaftarBuku& d, const string& kode);   // versi const dari cariKode
bool bukuMasihDipinjam(const DaftarTransaksi& t, const string& kode); // dipakai sebelum hapusBuku

void inisialisasi(DaftarTransaksi& t, int kapasitasAwal = KAPASITAS_AWAL); // overload
void bebaskan(DaftarTransaksi& t);                                         // overload
int  cariTransaksi(const DaftarTransaksi& t, int nomor);  // indeks, atau -1

// F3
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl);
// F4
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl);

// F8 - riwayat (rekursif)
int  hitungTransaksiAnggota(const DaftarTransaksi& t, const string& idAg, int idx);
int  tampilRiwayatRekursif(const DaftarTransaksi& t, const string& idAg, int idx);
void tampilRiwayat(const DaftarTransaksi& t, const string& idAg);

// ---------------------------------------------------------------------
// F7 LAPORAN BULANAN + F8 TOTAL DENDA  (laporan.cpp)
// ---------------------------------------------------------------------
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN]);
void isiRekapTahun(const DaftarTransaksi& t, const DaftarBuku& b,
                   int tahun, int rekap[][JML_BULAN]);    // filter tahun (TAHUN_SEMUA = semua)
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);

int totalKategori(const int rekap[][JML_BULAN], int kategori);
int totalBulan(const int rekap[][JML_BULAN], int bulan);
int totalSemua(const int rekap[][JML_BULAN]);
int kategoriTerbanyak(const int rekap[][JML_BULAN]);      // indeks 0..4, -1 bila semua nol

int totalDendaRekursif(const Transaksi arr[], int n);
int totalDendaTrace(const Transaksi arr[], int n, int level);   // versi bertrace untuk presentasi

// ---------------------------------------------------------------------
// FITUR TAMBAHAN: PENYIMPANAN BERKAS  (penyimpanan.cpp, memakai <fstream>)
// Berkas: <awalan>buku.txt, <awalan>anggota.txt, <awalan>transaksi.txt
// ---------------------------------------------------------------------
const string AWALAN_DATA = "data_";
enum HasilMuat { MUAT_OK, MUAT_BELUM_ADA, MUAT_RUSAK };

bool simpanData(const string& awalan, const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t);
// Memuat ke penampung sementara dulu; daftar asli baru diganti bila SEMUA berkas valid.
// MUAT_RUSAK: daftar asli tidak diubah dan 'pesan' berisi letak kesalahan.
HasilMuat muatData(const string& awalan, DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, string& pesan);

// Penyisipan senyap + tervalidasi (dipakai saat memuat berkas)
bool sisipAnggota(DaftarAnggota& a, const Anggota& ag);
bool sisipTransaksi(DaftarTransaksi& t, const Transaksi& tr);

#endif // SIPUS_H
