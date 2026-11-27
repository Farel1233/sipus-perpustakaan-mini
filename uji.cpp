// =====================================================================
//  uji.cpp  -  Pengujian otomatis F1-F8 (Modul A dan Modul B)
//  Build terpisah dari main.cpp karena punya main() sendiri.
// =====================================================================
#include "sipus.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static int lulus = 0;
static int gagal = 0;

void cek(bool kondisi, const string& nama) {
    if (kondisi) {
        ++lulus;
        cout << "[LULUS] " << nama << "\n";
    } else {
        ++gagal;
        cout << "[GAGAL] " << nama << "\n";
    }
}

// Membungkam keluaran cout selama objek hidup (agar log uji tetap bersih),
// tetapi teksnya masih bisa dibaca lewat teks().
struct Senyap {
    ostringstream buf;
    streambuf* lama;
    Senyap() : lama(cout.rdbuf(buf.rdbuf())) {}
    ~Senyap() { cout.rdbuf(lama); }
    string teks() const { return buf.str(); }
};

static bool tambahS(DaftarAnggota& a, const string& id) {
    Senyap s;
    return tambahAnggota(a, id, "Nama " + id, "Teknologi Informasi");
}
static bool pinjamS(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    const string& ag, const string& bk, Tanggal tgl) {
    Senyap s;
    return pinjamBuku(t, b, a, ag, bk, tgl);
}
static bool kembaliS(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                     int nomor, Tanggal tgl) {
    Senyap s;
    return kembalikanBuku(t, b, a, nomor, tgl);
}

int main() {
    cout << "=== PENGUJIAN OTOMATIS SiPus (F1-F8) ===\n";

    DaftarAnggota a;
    DaftarBuku b;
    DaftarTransaksi t;
    inisialisasi(a, 4);
    inisialisasi(b, 4);
    inisialisasi(t, 4);
    isiBukuContoh(b);   // BK-001(kat0,stok2) BK-002(kat1,stok1) BK-003..005 (kat2..4,stok3)

    cek(cariKode(b, "BK-002") == &b.data[1] && cariKode(b, "BK-999") == nullptr,
        "F5 cariKode menemukan (pointer) / mengembalikan nullptr bila tidak ada");

    // ---------------- ANGGOTA ----------------
    cek(a.kapasitas == KAPASITAS_AWAL, "Kapasitas awal anggota = 4");
    bool ok = tambahS(a, "AG-001");
    cek(ok && a.n == 1 && a.data[0].sedangPinjam == 0, "1. Menambah anggota berhasil");

    ok = tambahS(a, "AG-001");
    cek(!ok && a.n == 1, "2. ID anggota duplikat ditolak");
    cek(!tambahS(a, "A-1") && a.n == 1, "   Format ID salah ditolak");

    {
        Senyap s;
        ok = ubahAnggota(a, "AG-001", "Budi Santoso", "Sistem Informasi");
    }
    cek(ok && a.data[0].nama == "Budi Santoso" && a.data[0].prodi == "Sistem Informasi" && a.data[0].id == "AG-001",
        "3. Mengubah anggota berhasil");
    {
        Senyap s;
        ok = ubahAnggota(a, "AG-777", "X", "Y");
    }
    cek(!ok, "   Mengubah anggota yang tidak ada ditolak");

    for (int i = 2; i <= 5; ++i) tambahS(a, string("AG-00") + to_string(i));
    cek(a.n == 5 && a.kapasitas > KAPASITAS_AWAL && a.data[0].nama == "Budi Santoso",
        "4. Array anggota membesar otomatis (data lama aman)");
    cek(idBerikutnya(a) == "AG-006", "   Saran ID berikutnya = AG-006");

    // ---------------- PEMINJAMAN ----------------
    Tanggal p1 = {3, 11, 2026};
    ok = pinjamS(t, b, a, "AG-001", "BK-001", p1);   // transaksi 1
    cek(ok && t.n == 1 && t.data[0].nomor == 1 && !t.data[0].selesai &&
            b.data[0].stok == 1 && b.data[0].totalDipinjam == 1 && a.data[0].sedangPinjam == 1,
        "5. Peminjaman berhasil (stok -1, sedangPinjam +1, totalDipinjam +1)");
    Tanggal batas = tambahHari(p1, BATAS_HARI);
    cek(batas.hari == 10 && batas.bulan == 11 && batas.tahun == 2026, "   Batas kembali = 10/11/2026");

    int nSebelum = t.n;
    ok = pinjamS(t, b, a, "AG-999", "BK-001", p1);
    cek(!ok && t.n == nSebelum && b.data[0].stok == 1, "6. Peminjaman ditolak: anggota tidak ditemukan");
    ok = pinjamS(t, b, a, "AG-002", "BK-999", p1);
    cek(!ok && t.n == nSebelum && a.data[1].sedangPinjam == 0, "7. Peminjaman ditolak: buku tidak ditemukan");

    Tanggal p2 = {5, 11, 2026};
    pinjamS(t, b, a, "AG-002", "BK-002", p2);        // transaksi 2, stok BK-002 -> 0
    ok = pinjamS(t, b, a, "AG-003", "BK-002", p2);
    cek(!ok && b.data[1].stok == 0 && a.data[2].sedangPinjam == 0, "8. Peminjaman ditolak: stok habis");

    pinjamS(t, b, a, "AG-001", "BK-003", {4, 11, 2026});   // transaksi 3
    pinjamS(t, b, a, "AG-001", "BK-004", {6, 11, 2026});   // transaksi 4
    int stokBk5 = b.data[4].stok;
    ok = pinjamS(t, b, a, "AG-001", "BK-005", {7, 11, 2026});
    cek(!ok && a.data[0].sedangPinjam == 3 && b.data[4].stok == stokBk5, "9. Peminjaman buku keempat ditolak");

    // pinjam tambahan lintas tahun untuk uji laporan & pembesaran transaksi
    pinjamS(t, b, a, "AG-003", "BK-005", {15, 12, 2025});  // transaksi 5 (tahun 2025)
    pinjamS(t, b, a, "AG-004", "BK-005", {20, 1, 2026});   // transaksi 6
    cek(t.n == 6 && t.kapasitas > KAPASITAS_AWAL && t.data[0].nomor == 1 && t.data[5].nomor == 6 &&
            t.data[3].kodeBuku == "BK-004",
        "18. Pembesaran array transaksi berhasil (data lama aman)");

    // ---------------- PENGEMBALIAN ----------------
    ok = kembaliS(t, b, a, 3, {11, 11, 2026});       // pinjam 04/11 -> 7 hari persis
    cek(ok && t.data[2].selesai && t.data[2].denda == 0 && b.data[2].stok == 3 && a.data[0].sedangPinjam == 2 &&
            t.data[2].tglKembali.hari == 11,
        "10. Pengembalian tepat waktu -> denda Rp0 (stok +1, sedangPinjam -1)");

    ok = kembaliS(t, b, a, 1, {13, 11, 2026});       // 03/11 -> 13/11 = 10 hari
    cek(ok && t.data[0].denda == 3000 && t.data[0].selesai && b.data[0].stok == 2,
        "11. Pengembalian terlambat 3 hari -> denda Rp3.000");

    int stokSetelah = b.data[0].stok;
    ok = kembaliS(t, b, a, 1, {14, 11, 2026});
    cek(!ok && b.data[0].stok == stokSetelah && t.data[0].denda == 3000, "12. Pengembalian dua kali ditolak");

    cek(!kembaliS(t, b, a, 4, {5, 11, 2026}) && !t.data[3].selesai, "    Pengembalian sebelum tanggal pinjam ditolak");
    cek(!kembaliS(t, b, a, 99, {5, 11, 2026}), "    Nomor transaksi tidak ada ditolak");

    kembaliS(t, b, a, 2, {20, 11, 2026});            // 05/11 -> 20/11 = 15 hari -> 8 hari x 1000
    cek(t.data[1].denda == 8000, "    Terlambat 8 hari -> denda Rp8.000");

    // ---------------- SELISIH HARI ----------------
    cek(selisihHari({3, 11, 2026}, {13, 11, 2026}) == 10, "13. Selisih 03/11/2026 -> 13/11/2026 = 10 hari");
    cek(selisihHari({28, 2, 2026}, {3, 3, 2026}) == 3, "    Lintas bulan: 28/02/2026 -> 03/03/2026 = 3");
    cek(selisihHari({30, 12, 2025}, {2, 1, 2026}) == 3, "    Lintas tahun: 30/12/2025 -> 02/01/2026 = 3");
    cek(selisihHari({1, 1, 2026}, {1, 1, 2027}) == 365, "    Setahun biasa = 365 hari");

    // ---------------- KABISAT ----------------
    cek(selisihHari({28, 2, 2024}, {1, 3, 2024}) == 2, "14. Kabisat 2024: 28/02 -> 01/03 = 2 hari");
    cek(selisihHari({28, 2, 2025}, {1, 3, 2025}) == 1, "    Non-kabisat 2025: 28/02 -> 01/03 = 1 hari");
    cek(tahunKabisat(2000) && !tahunKabisat(2100) && tahunKabisat(2024), "    Aturan kabisat 2000/2100/2024");
    cek(selisihHari({29, 2, 2025}, {1, 3, 2025}) == SELISIH_TIDAK_VALID && !tanggalValid({31, 4, 2026}),
        "    Tanggal tidak sah terdeteksi (29/02/2025, 31/04/2026)");
    cek(selisihHari({13, 11, 2026}, {3, 11, 2026}) == -10, "    Selisih negatif bila akhir < awal");

    // ---------------- DENDA ----------------
    cek(hitungDenda(7) == 0 && hitungDenda(3) == 0 && hitungDenda(10) == 3000 && hitungTerlambat(10) == 3,
        "    Rumus denda (7->0, 3->0, 10->3000)");
    cek(formatRupiah(3000) == "Rp3.000" && formatRupiah(0) == "Rp0" && formatRupiah(1234567) == "Rp1.234.567",
        "    Format rupiah");

    // ---------------- RIWAYAT ----------------
    cek(hitungTransaksiAnggota(t, "AG-001", 0) == 3 && hitungTransaksiAnggota(t, "AG-002", 0) == 1,
        "15. Riwayat: jumlah transaksi per anggota benar");
    int tercetak;
    {
        Senyap s;
        tercetak = tampilRiwayatRekursif(t, "AG-001", 0);
    }
    cek(tercetak == 3, "    Penelusuran rekursif menampilkan 3 baris untuk AG-001");
    string pesan;
    {
        Senyap s;
        tampilRiwayat(t, "AG-005");
        pesan = s.teks();
    }
    cek(pesan.find("belum memiliki transaksi") != string::npos, "    Pesan jika anggota belum punya transaksi");

    // ---------------- LAPORAN ----------------
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekapTahun(t, b, 2026, rekap);
    cek(rekap[0][10] == 1 && rekap[1][10] == 1 && rekap[2][10] == 1 && rekap[3][10] == 1 && rekap[4][0] == 1 &&
            totalSemua(rekap) == 5 && totalBulan(rekap, 10) == 4 && totalKategori(rekap, 4) == 1,
        "16. Laporan 2026 sesuai transaksi (tahun 2025 tidak tercampur)");
    isiRekapTahun(t, b, 2025, rekap);
    cek(totalSemua(rekap) == 1 && rekap[4][11] == 1, "    Laporan 2025 hanya berisi transaksi Des 2025");
    isiRekap(t, b, rekap);
    cek(totalSemua(rekap) == 6 && kategoriTerbanyak(rekap) == 4 && totalKategori(rekap, 4) == 2,
        "    isiRekap (semua tahun): total 6, kategori terpopuler = Umum");
    int kosong[JML_KATEGORI][JML_BULAN] = {};
    cek(kategoriTerbanyak(kosong) == -1, "    Kategori terpopuler = -1 bila tidak ada data");

    // ---------------- TOTAL DENDA REKURSIF ----------------
    cek(totalDendaRekursif(t.data, t.n) == 11000, "17. Total denda rekursif = Rp11.000 (3.000 + 8.000)");
    Transaksi contoh[4] = {};
    contoh[0].denda = 2000;
    contoh[1].denda = 3000;
    contoh[2].denda = 0;
    contoh[3].denda = 5000;
    cek(totalDendaRekursif(contoh, 4) == 10000, "    Contoh spesifikasi 2.000+3.000+0+5.000 = Rp10.000");
    cek(totalDendaRekursif(contoh, 0) == 0, "    Base case n = 0 -> 0");
    cek(t.data[3].selesai == false && t.data[3].denda == 0, "    Transaksi belum selesai berdenda Rp0");

    // ---------------- PARAMETER KELUARAN & ATURAN HAPUS BUKU ----------------
    int lama = -1, telat = -1, den = -1;
    cek(hitungPengembalian({3, 11, 2026}, {13, 11, 2026}, lama, telat, den) && lama == 10 && telat == 3 && den == 3000,
        "F4 hitungPengembalian (parameter keluaran): 10 hari, terlambat 3, Rp3.000");
    cek(!hitungPengembalian({13, 11, 2026}, {3, 11, 2026}, lama, telat, den), "    hitungPengembalian menolak kembali < pinjam");
    cek(bukuMasihDipinjam(t, "BK-004") && !bukuMasihDipinjam(t, "BK-001"),
        "    bukuMasihDipinjam: BK-004 masih dipinjam, BK-001 sudah kembali");

    // ---------------- PENGUJIAN SILANG: MODUL BUKU (F1, F5, F6) ----------------
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});   // memicu pembesaran
    cek(d.n == 3 && d.kapasitas >= 3 && d.data[0].kode == "BK-002", "F1 array buku membesar (data lama aman)");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda) && d.n == 3, "F1 kode buku ganda ditolak");
    cek(cariKode(d, "BK-999") == nullptr, "F5 mencari kode yang tidak ada -> nullptr");
    {
        Senyap s;
        cariJudul(d, "sTrUkTuR");
        string keluar = s.teks();
        cek(keluar.find("BK-002") != string::npos && keluar.find("BK-001") == string::npos,
            "F5 cariJudul tidak peka huruf besar/kecil");
    }
    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002" && d.data[2].kode == "BK-003" &&
            d.data[0].judul == "Algoritma",
        "F6 urutkanKode menukar record utuh");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2 && binarySearchKode(d.data, 0, d.n - 1, "BK-009") == -1,
        "F5 binary search rekursif (ada -> 2, tidak ada -> -1)");
    cek(hapusBuku(d, "BK-002") && d.n == 2 && !hapusBuku(d, "BK-002"), "F1 hapus buku (ada -> true, tidak ada -> false)");
    bebaskan(d);
    cek(d.data == nullptr, "F1 memori buku (d) dibebaskan");

    // ---------------- MODUL BUKU LANJUTAN (F1, F6) ----------------
    DaftarBuku e;
    inisialisasi(e, 4);
    cek(kodeBukuValid("BK-001") && !kodeBukuValid("BK-1") && !kodeBukuValid("XX-001") && !kodeBukuValid("BK-0A1"),
        "F1 validasi format kode buku BK-xxx");
    cek(!tambahBuku(e, {"BK-1", "J", "P", 0, 2020, 1, 0}) && !tambahBuku(e, {"BK-001", "J", "P", 9, 2020, 1, 0}) &&
            !tambahBuku(e, {"BK-001", "J", "P", 0, 2020, -1, 0}) && !tambahBuku(e, {"BK-001", "", "P", 0, 2020, 1, 0}) &&
            !tambahBuku(e, {"BK-001", "J", "P", 0, 20, 1, 0}) && e.n == 0,
        "F1 data buku tidak valid ditolak (kode, kategori, stok, judul kosong, tahun)");
    tambahBuku(e, {"BK-001", "Zebra Data", "Z", 0, 2020, 2, 5});
    tambahBuku(e, {"BK-002", "algoritma", "A", 1, 2021, 2, 9});
    tambahBuku(e, {"BK-003", "Basis Data", "B", 2, 2022, 1, 0});
    cek(e.n == 3 && kodeBukuBerikutnya(e) == "BK-004", "F1 saran kode berikutnya = BK-004");
    cek(ubahBuku(e, "BK-003", "Basis Data Lanjut", "", TIDAK_DIUBAH, 2023, 4) &&
            cariKode(e, "BK-003")->judul == "Basis Data Lanjut" && cariKode(e, "BK-003")->tahun == 2023 &&
            cariKode(e, "BK-003")->stok == 4 && cariKode(e, "BK-003")->penulis == "B" &&
            cariKode(e, "BK-003")->kategori == 2,
        "F1 ubah buku (field kosong/TIDAK_DIUBAH dipertahankan)");
    cek(!ubahBuku(e, "BK-999", "X", "", TIDAK_DIUBAH, TIDAK_DIUBAH, TIDAK_DIUBAH) &&
            !ubahBuku(e, "BK-003", "Judul Baru", "", 9, TIDAK_DIUBAH, TIDAK_DIUBAH) &&
            cariKode(e, "BK-003")->judul == "Basis Data Lanjut",
        "F1 ubah buku ditolak bila kode tidak ada / nilai tidak valid (tanpa perubahan setengah jalan)");
    urutkanJudul(e);
    cek(e.data[0].kode == "BK-002" && e.data[1].kode == "BK-003" && e.data[2].kode == "BK-001",
        "F6 urutkan judul (tidak peka huruf besar/kecil)");
    urutkanDipinjam(e);                  // total dipinjam: BK-002=9, BK-001=5, BK-003=0
    cek(e.data[0].kode == "BK-002" && e.data[1].kode == "BK-001" && e.data[2].kode == "BK-003",
        "F6 urutkan jumlah dipinjam (terbanyak dulu)");
    urutkanKode(e);
    cek(binarySearchKode(e.data, 0, e.n - 1, "BK-002") == 1 && e.data[2].judul == "Basis Data Lanjut",
        "F6 urut kode lalu binary search; record ikut berpindah utuh");
    {
        Senyap s;
        tampilBuku(e);
        string keluar = s.teks();
        cek(keluar.find("BK-001") != string::npos && keluar.find("Total judul: 3") != string::npos,
            "F1 tampilBuku menampilkan tabel");
    }
    bebaskan(e);
    cek(e.data == nullptr && e.n == 0, "F1 memori buku (e) dibebaskan");

    // ---------------- FITUR TAMBAHAN: PENYIMPANAN BERKAS ----------------
    {
        DaftarBuku b1;
        DaftarAnggota a1;
        DaftarTransaksi t1;
        inisialisasi(b1, 4);
        inisialisasi(a1, 4);
        inisialisasi(t1, 4);
        isiBukuContoh(b1);
        tambahBuku(b1, {"BK-006", "Judul | Pipa", "Penulis", 1, 2020, 2, 0});   // '|' harus diganti '/'
        tambahS(a1, "AG-001");
        tambahS(a1, "AG-002");
        pinjamS(t1, b1, a1, "AG-001", "BK-001", {3, 11, 2026});
        pinjamS(t1, b1, a1, "AG-002", "BK-002", {5, 11, 2026});
        kembaliS(t1, b1, a1, 1, {13, 11, 2026});
        cek(simpanData("uji_tmp_", b1, a1, t1), "Berkas: simpanData berhasil");

        DaftarBuku b2;
        DaftarAnggota a2;
        DaftarTransaksi t2;
        inisialisasi(b2, 4);
        inisialisasi(a2, 4);
        inisialisasi(t2, 4);
        string pesan;
        HasilMuat hm = muatData("uji_tmp_", b2, a2, t2, pesan);
        cek(hm == MUAT_OK && b2.n == 6 && a2.n == 2 && t2.n == 2, "Berkas: muatData memulihkan jumlah buku/anggota/transaksi");
        cek(t2.n == 2 && t2.data[0].selesai && t2.data[0].denda == 3000 && !t2.data[1].selesai &&
                a2.data[0].sedangPinjam == 0 && a2.data[1].sedangPinjam == 1 && cariKode(b2, "BK-002")->stok == 0 &&
                cariKode(b2, "BK-001")->totalDipinjam == 1 && cariKode(b2, "BK-006")->judul == "Judul / Pipa",
            "Berkas: isi data identik (status, denda, stok, sedangPinjam, '|' diganti '/')");
        cek(pinjamS(t2, b2, a2, "AG-001", "BK-003", {20, 11, 2026}) && t2.n == 3 && t2.data[2].nomor == 3,
            "Berkas: nomor transaksi berlanjut setelah data dimuat");
        bebaskan(b2);
        bebaskan(a2);
        bebaskan(t2);

        // Berkas belum ada -> data tidak diubah
        pesan = "x";
        cek(muatData("tidak_ada_", b1, a1, t1, pesan) == MUAT_BELUM_ADA && b1.n == 6 && a1.n == 2,
            "Berkas: berkas belum ada -> MUAT_BELUM_ADA, data asli tidak berubah");

        // Berkas rusak -> ditolak, data asli aman
        {
            ofstream rusak("uji_rusak_buku.txt");
            rusak << "SIPUS-BUKU 1\n" << "BK-001|Judul|Penulis|x|2020|1|0\n";
        }
        pesan.clear();
        cek(muatData("uji_rusak_", b1, a1, t1, pesan) == MUAT_RUSAK && !pesan.empty() && b1.n == 6 && a1.n == 2 && t1.n == 2,
            "Berkas: berkas rusak ditolak, data asli tidak berubah");
        {
            ofstream rusak("uji_rusak_buku.txt");
            rusak << "SIPUS-BUKU 1\n" << "BK-001|Judul|Penulis|0|2020|1|0\n" << "BK-001|Ganda|Penulis|0|2020|1|0\n";
        }
        cek(muatData("uji_rusak_", b1, a1, t1, pesan) == MUAT_RUSAK, "Berkas: kode buku ganda dalam berkas ditolak");

        bebaskan(b1);
        bebaskan(a1);
        bebaskan(t1);
        remove("uji_tmp_buku.txt");
        remove("uji_tmp_anggota.txt");
        remove("uji_tmp_transaksi.txt");
        remove("uji_rusak_buku.txt");
    }

    // ---------------- MEMORI ----------------
    bebaskan(a);
    bebaskan(t);
    bebaskan(b);
    cek(a.data == nullptr && a.n == 0 && a.kapasitas == 0 && t.data == nullptr && t.n == 0 &&
            t.kapasitas == 0 && b.data == nullptr,
        "19. Memori berhasil dibebaskan (pointer nullptr, n = 0)");

    cout << "\nHASIL: " << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
