TUGAS BESAR PROYEK PEMROGRAMAN DAN STRUKTUR DATA
SiPus: Sistem Peminjaman Perpustakaan Mini

Kelompok  : -
Kelas     : Pemrograman dan Struktur Data (B)
Anggota 1 : Cindy Norlina Koa / 260530911155 (Mahasiswa A - Modul Buku)
Anggota 2 : Farel Fahardyan Buchori / 260530911086  (Mahasiswa B - Anggota, Transaksi & Laporan)
Repositori: https://github.com/Farel1233/sipus-perpustakaan-mini.git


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
  
Dalam pengerjaan tugas besar ini, kelompok kami menggunakan Claude (Anthropic)
sebagai alat bantu belajar dan pengembangan. Rincian penggunaannya:

1. Perancangan: membantu menerjemahkan spesifikasi tugas menjadi rancangan
   struktur data (struct, array dinamis)
2. Penulisan kode : transaksi dan denda (F3, F4), laporan bulanan dan total denda rekursif (F7, F8), fitur
   tambahan penyimpanan berkas, serta menu utama.
3. Pengujian: membantu menyusun kasus uji otomatis dan skenario pengujian memori.

Langkah yang kami lakukan sendiri: membantu menyusun kode modul buku (F1, F5, F6), modul anggota (F2),
mengompilasi dan menjalankan di VS Code, mencoba setiap menu, memeriksa hasil uji,
membuat repositori GitHub, mengambil screenshot bukti, merekam video demo.
