# SISTEM JADWAL BUS AKAP

## Deskripsi
Program ini merupakan aplikasi berbasis bahasa C++ untuk mengelola data Perusahaan Otobus (PO) dan trayek bus Antar Kota Antar Provinsi (AKAP).

Program dibuat sebagai Tugas Besar mata kuliah Struktur Data dengan menerapkan Multi Linked List (MLL) dan Binary Search Tree (BST).

## Fitur Program
1. Menambahkan data PO.
2. Menambahkan trayek bus.
3. Menampilkan seluruh data PO dan trayek.
4. Menampilkan jadwal keberangkatan secara berurutan.
5. Mencari trayek berdasarkan rentang waktu.
6. Menghapus atau membatalkan trayek.
7. Menampilkan statistik PO dan tujuan populer.
8. Mencari alternatif trayek dengan tujuan yang sama dari PO lain.
9. Menambahkan keterlambatan keberangkatan.
10. Menghapus PO beserta seluruh trayeknya.

## Struktur Data
- **Multi Linked List (MLL):** Digunakan untuk menyimpan data PO sebagai parent dan trayek sebagai child.
- **Binary Search Tree (BST):** Digunakan untuk menyimpan pointer trayek dan mengurutkan jadwal berdasarkan jam keberangkatan.

## Struktur File
- `MLL.h` dan `MLL.cpp` : Deklarasi dan implementasi Multi Linked List.
- `BST.h` dan `BST.cpp` : Deklarasi dan implementasi Binary Search Tree.
- `main.cpp` : Program utama dan menu aplikasi.
- `AKAP.cbp` : File project Code::Blocks.

## Cara Menjalankan
1. Buka file `AKAP.cbp` menggunakan Code::Blocks.
2. Lakukan Build and Run.
3. Program akan menampilkan menu utama.
4. Pilih fitur sesuai kebutuhan.

## Keterangan
Jam keberangkatan disimpan dalam bentuk menit sejak pukul 00.00.

Contoh:
- 450 = 07.30
- 540 = 09.00
- 615 = 10.15
- 780 = 13.00
- 930 = 15.30

## Identitas
- Mata Kuliah: Struktur Data
- Program Studi: S1 Informatika
- Universitas: Telkom University
- Tahun: 2026
