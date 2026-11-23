TUGAS BESAR PROYEK PEMROGRAMAN DAN STRUKTUR DATA
SiPus: Sistem Peminjaman Perpustakaan Mini

Kelompok  : [isi nomor kelompok]
Kelas     : [isi kelas]
Anggota 1 : [Nama / NIM]  (Mahasiswa A - Modul Buku)
Anggota 2 : [Nama / NIM]  (Mahasiswa B - Anggota, Transaksi & Laporan)
Repositori: [isi link GitHub]

STATUS INTEGRASI
- buku_stub.cpp adalah implementasi SEMENTARA Modul Buku. Setelah buku.cpp milik
  Mahasiswa A siap, ganti buku_stub.cpp dengan buku.cpp pada perintah kompilasi.

KOMPILASI (dari folder kode/)
  Program utama:
    g++ -std=c++17 -Wall -Wextra main.cpp anggota.cpp transaksi.cpp laporan.cpp buku_stub.cpp -o sipus
    ./sipus            (Windows: sipus.exe)

  Pengujian otomatis:
    g++ -std=c++17 -Wall -Wextra uji.cpp anggota.cpp transaksi.cpp laporan.cpp buku_stub.cpp -o uji
    ./uji

  Pengujian memori (AddressSanitizer, Linux/WSL):
    g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined main.cpp anggota.cpp transaksi.cpp laporan.cpp buku_stub.cpp -o sipus_asan
    g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined uji.cpp anggota.cpp transaksi.cpp laporan.cpp buku_stub.cpp -o uji_asan
    ./uji_asan
    ./sipus_asan

PENGGUNAAN ALAT BANTU AI
  [isi: sebutkan alat AI yang dipakai dan bagian kode yang dibantu]
