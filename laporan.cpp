// =====================================================================
//  laporan.cpp  -  F7 Laporan Bulanan (array 2D) dan F8 Total Denda (rekursif)
// =====================================================================
#include "sipus.h"

#include <iomanip>
#include <iostream>

using namespace std;

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

static const char* NAMA_BULAN[JML_BULAN] = {
    "Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};

// ---------------------------------------------------------------------
// Mengisi rekap[kategori][bulan] dari transaksi.
// Tahun difilter oleh 'tahun' (TAHUN_SEMUA = tidak difilter).
// Yang dihitung adalah TANGGAL PEMINJAMAN, termasuk transaksi yang belum selesai.
// ---------------------------------------------------------------------
void isiRekapTahun(const DaftarTransaksi& t, const DaftarBuku& b,
                   int tahun, int rekap[][JML_BULAN]) {
    // Perulangan bersarang: nolkan seluruh sel.
    for (int k = 0; k < JML_KATEGORI; ++k)
        for (int m = 0; m < JML_BULAN; ++m)
            rekap[k][m] = 0;

    for (int i = 0; i < t.n; ++i) {
        const Transaksi& tr = t.data[i];
        if (tahun != TAHUN_SEMUA && tr.tglPinjam.tahun != tahun) continue;
        if (tr.tglPinjam.bulan < 1 || tr.tglPinjam.bulan > JML_BULAN) continue;

        const Buku* bk = cariKodeBaca(b, tr.kodeBuku);
        if (bk == nullptr) continue;
        int kat = bk->kategori;                           // 0..JML_KATEGORI-1
        if (kat < 0 || kat >= JML_KATEGORI) continue;

        rekap[kat][tr.tglPinjam.bulan - 1]++;
    }
}

// Prototipe wajib: tanpa filter tahun (semua tahun digabung).
// Untuk laporan per tahun gunakan isiRekapTahun().
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN]) {
    isiRekapTahun(t, b, TAHUN_SEMUA, rekap);
}

// ---------------------------------------------------------------------
// Fungsi total
// ---------------------------------------------------------------------
int totalKategori(const int rekap[][JML_BULAN], int kategori) {
    int total = 0;
    for (int m = 0; m < JML_BULAN; ++m) total += rekap[kategori][m];
    return total;
}

int totalBulan(const int rekap[][JML_BULAN], int bulan) {
    int total = 0;
    for (int k = 0; k < JML_KATEGORI; ++k) total += rekap[k][bulan];
    return total;
}

int totalSemua(const int rekap[][JML_BULAN]) {
    int total = 0;
    for (int k = 0; k < JML_KATEGORI; ++k)
        for (int m = 0; m < JML_BULAN; ++m) total += rekap[k][m];
    return total;
}

// Indeks kategori dengan total terbesar; bila seri, kategori dengan indeks terkecil.
int kategoriTerbanyak(const int rekap[][JML_BULAN]) {
    int terbaik = -1;
    int nilaiTerbaik = 0;
    for (int k = 0; k < JML_KATEGORI; ++k) {
        int tot = totalKategori(rekap, k);
        if (tot > nilaiTerbaik) {
            nilaiTerbaik = tot;
            terbaik = k;
        }
    }
    return terbaik;
}

// ---------------------------------------------------------------------
// Tabel laporan
// ---------------------------------------------------------------------
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    const int wKat = 14, wBln = 5, wTot = 7;
    const int lebar = wKat + JML_BULAN * wBln + wTot;

    cout << string(lebar, '=') << "\n";
    cout << left << setw(wKat) << "Kategori";
    for (int m = 0; m < JML_BULAN; ++m) cout << right << setw(wBln) << NAMA_BULAN[m];
    cout << right << setw(wTot) << "Total" << "\n";
    cout << string(lebar, '-') << "\n";

    for (int k = 0; k < JML_KATEGORI; ++k) {
        cout << left << setw(wKat) << namaKategori[k];
        for (int m = 0; m < JML_BULAN; ++m) cout << right << setw(wBln) << rekap[k][m];
        cout << right << setw(wTot) << totalKategori(rekap, k) << "\n";
    }

    cout << string(lebar, '-') << "\n";
    cout << left << setw(wKat) << "Total/Bulan";
    for (int m = 0; m < JML_BULAN; ++m) cout << right << setw(wBln) << totalBulan(rekap, m);
    cout << right << setw(wTot) << totalSemua(rekap) << "\n";
    cout << string(lebar, '=') << "\n";

    cout << "Total keseluruhan peminjaman : " << totalSemua(rekap) << "\n";
    int top = kategoriTerbanyak(rekap);
    if (top < 0)
        cout << "Kategori terpopuler          : - (belum ada peminjaman)\n";
    else
        cout << "Kategori terpopuler          : " << namaKategori[top] << " ("
             << totalKategori(rekap, top) << " peminjaman)\n";
}

// ---------------------------------------------------------------------
// F8 - TOTAL DENDA REKURSIF
//   Base case     : n == 0  -> 0
//   Recursive case: denda transaksi terakhir (arr[n-1]) + total untuk n-1 data pertama
// Transaksi yang belum selesai tercatat denda = 0 sehingga tidak menambah total.
// ---------------------------------------------------------------------
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n == 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// Versi yang sama, tetapi mencetak setiap "panggil" dan "kembali" agar call stack
// dapat diperlihatkan saat presentasi.
int totalDendaTrace(const Transaksi arr[], int n, int level) {
    string jorok(static_cast<size_t>(level) * 2, ' ');
    cout << jorok << "-> panggil totalDenda(n=" << n << ")\n";
    if (n == 0) {
        cout << jorok << "<- base case, kembali 0\n";
        return 0;
    }
    int sisa = totalDendaTrace(arr, n - 1, level + 1);
    int hasil = arr[n - 1].denda + sisa;
    cout << jorok << "<- n=" << n << ": denda[" << (n - 1) << "]=" << arr[n - 1].denda
         << " + sisa=" << sisa << " -> kembali " << hasil << "\n";
    return hasil;
}
