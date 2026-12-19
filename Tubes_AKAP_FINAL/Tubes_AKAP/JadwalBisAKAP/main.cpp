#include "MLL.h"
#include "BST.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

//Fungsi bantu buat tampilannya
// I.S. panjang berisi jumlah karakter garis yang akan ditampilkan.
// F.S. Garis pemisah dengan panjang sesuai parameter ditampilkan ke layar.
void garis(int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << "=";
    }
    cout << endl;
}

// I.S. teks berisi judul dan panjangGaris berisi panjang garis pemisah.
// F.S. Judul ditampilkan di antara garis pemisah sesuai panjangGaris.
void judul(string teks, int panjangGaris) {
    cout << endl;
    garis(panjangGaris);
    cout << "                    " << teks << endl;
    garis(panjangGaris);
}

// I.S. panjangGaris berisi panjang garis pemisah tabel.
// F.S. Header kolom data trayek ditampilkan ke layar.
void tampilkanHeaderTrayek(int panjangGaris) {
    cout << left
         << setw(12) << "Kode PO"
         << setw(18) << "Nama PO"
         << setw(14) << "No Trayek"
         << setw(18) << "Tujuan"
         << setw(10) << "Jam"
         << setw(10) << "Kapasitas" << endl;
    garis(panjangGaris);
}

//Keluar dari menu
// I.S. pilihanAwal berisi nilai awal untuk variabel pilihan pengguna.
// F.S. Menghasilkan true jika kembali ke menu dan false jika memilih keluar.
bool pilihanKembali(int pilihanAwal) {
    int pilihan = pilihanAwal;

    do {
        cout << endl;
        cout << "================================" << endl;
        cout << "1. Kembali ke Menu Utama" << endl;
        cout << "0. Keluar Program" << endl;
        cout << "================================" << endl;
        cout << "Pilihan: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');

            pilihan = -1;
            cout << "Input harus berupa angka!" << endl;
        } else if (pilihan != 0 && pilihan != 1) {
            cout << "Pilihan tidak valid! Masukkan 0 atau 1." << endl;
        }

    } while (pilihan != 0 && pilihan != 1);

    if (pilihan == 0) {
        cout << "Terima kasih telah menggunakan program." << endl;
        return false;
    }
    return true;
}

// Fungsi bantu buat statistik
// I.S. daftarPO dan tujuan pencarian tersedia.
// F.S. Menghasilkan jumlah trayek dengan tujuan yang sama.
int hitungTujuan(ListPO daftarPO, string tujuan) {
    int jumlah = 0;
    adrPO po = daftarPO.first;

    while (po != nullptr) {
        adrTrayek t = po->trayekPertama;

        while (t != nullptr) {
            if (t->info.tujuan == tujuan) {
                jumlah++;
            }

            t = t->next;
        }

        po = po->next;
    }

    return jumlah;
}

// Menampilkan PO dengan trayek terbanyak
// I.S. daftarPO terdefinisi.
// F.S. Menampilkan PO yang memiliki jumlah trayek terbanyak atau pesan jika data belum tersedia.
void tampilkanPOTrayekTerbanyak(ListPO daftarPO) {

    if (daftarPO.first == nullptr) {
        cout << "Belum ada data PO." << endl;
        return;
    }

    if (hitungTotalTrayek(daftarPO) == 0) {
        cout << "Belum ada data trayek." << endl;
        return;
    }
    int maksimal = 0;
    adrPO po = daftarPO.first;

    while (po != nullptr) {
        int jumlah = hitungJumlahTrayekPO(po);

        if (jumlah > maksimal) {
            maksimal = jumlah;
        }

        po = po->next;
    }

    judul("PO DENGAN TRAYEK TERBANYAK", 75);

    cout << left
         << setw(15) << "Kode PO"
         << setw(25) << "Nama PO"
         << setw(15) << "Jumlah Trayek" << endl;

    garis(75);

    po = daftarPO.first;

    while (po != nullptr) {
        if (hitungJumlahTrayekPO(po) == maksimal) {
            cout << left
                 << setw(15) << po->info.kode
                 << setw(25) << po->info.nama
                 << setw(15) << maksimal << endl;
        }

        po = po->next;
    }

    garis(75);
}

// Menampilkan tujuan paling populer

// I.S. daftarPO terdefinisi.
// F.S. Menampilkan tujuan dengan jumlah trayek terbanyak atau pesan jika data belum tersedia.
void tampilkanTujuanTerpopuler(ListPO daftarPO) {

    if (daftarPO.first == nullptr) {
        cout << "Belum ada data PO." << endl;
        return;
    }

    if (hitungTotalTrayek(daftarPO) == 0) {
        cout << "Belum ada data trayek." << endl;
        return;
    }

    int maksimal = 0;
    adrPO po = daftarPO.first;

    // Mencari jumlah trayek tujuan terbanyak
    while (po != nullptr) {
        adrTrayek t = po->trayekPertama;

        while (t != nullptr) {
            int jumlah = hitungTujuan(daftarPO, t->info.tujuan);

            if (jumlah > maksimal) {
                maksimal = jumlah;
            }

            t = t->next;
        }

        po = po->next;
    }

    cout << endl;
    cout << "========================================" << endl;
    cout << "          TUJUAN PALING POPULER" << endl;
    cout << "========================================" << endl;

    cout << left
         << setw(25) << "Tujuan"
         << setw(20) << "Jumlah Trayek" << endl;

    // menampilkan tujuan yang jumlahnya sama dengan maksimal
    po = daftarPO.first;

    while (po != nullptr) {
        adrTrayek t = po->trayekPertama;

        while (t != nullptr) {
            bool sudahDitampilkan = false;

            // apkh tujuan sudah pernah muncul sebelumnya?
            adrPO cekPO = daftarPO.first;

            while (cekPO != po && !sudahDitampilkan) {
                adrTrayek cek = cekPO->trayekPertama;

                while (cek != nullptr && !sudahDitampilkan) {
                    if (cek->info.tujuan == t->info.tujuan) {
                        sudahDitampilkan = true;
                    }
                    cek = cek->next;
                }

                cekPO = cekPO->next;
            }

            adrTrayek cek = po->trayekPertama;

            while (cek != t && !sudahDitampilkan) {
                if (cek->info.tujuan == t->info.tujuan) {
                    sudahDitampilkan = true;
                }
                cek = cek->next;
            }

            if (!sudahDitampilkan &&
                hitungTujuan(daftarPO, t->info.tujuan) == maksimal) {

                cout << left
                     << setw(25) << t->info.tujuan
                     << setw(20) << maksimal << endl;
            }

            t = t->next;
        }

        po = po->next;
    }

}


// Fungsi untuk menu
// I.S. namaProgram berisi nama sistem yang akan ditampilkan.
// F.S. Menu utama ditampilkan ke layar.
void tampilkanMenu(string namaProgram) {
    judul(namaProgram, 75);

    cout << "|  1. Tambah PO                                      |" << endl;
    cout << "|  2. Tambah Trayek                                  |" << endl;
    cout << "|  3. Tampilkan Semua PO dan Trayek                  |" << endl;
    cout << "|  4. Tampilkan Jadwal Keberangkatan (BST)           |" << endl;
    cout << "|  5. Cari Trayek Berdasarkan Rentang Waktu          |" << endl;
    cout << "|  6. Batalkan Trayek                                |" << endl;
    cout << "|  7. Statistik PO dan Tujuan                        |" << endl;
    cout << "|  8. Cari Trayek Alternatif                         |" << endl;
    cout << "|  9. Delay Trayek                                   |" << endl;
    cout << "| 10. Hapus PO                                       |" << endl;
    cout << "|  0. Keluar                                         |" << endl;

    garis(75);
    cout << "Pilih menu: ";
}

// I.S. pilih berisi nomor menu; daftarPO dan tree merupakan struktur data program.
// F.S. Perintah sesuai nomor menu dijalankan. Nilai pilih menjadi 0 jika pengguna memilih keluar.
void prosesPilihanMenu(int &pilih, ListPO &daftarPO, TreeBST &tree) {
        switch (pilih) {

            //Kasus 1 : Tambah PO
            case 1: {
                string kode, nama;

                judul("TAMBAH PERUSAHAAN OTOBUS", 75);

                cout << "Kode PO : ";

                if (!(cin >> kode)) {
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Input kode PO tidak valid!" << endl;
                } else if (cariPO(daftarPO, kode) != nullptr) {
                    cout << "Kode PO sudah digunakan." << endl;
                } else {
                    cout << "Nama PO : ";

                    if (!(cin >> nama)) {
                        cin.clear();
                        cin.ignore(10000, '\n');

                        cout << "Input nama PO tidak valid!" << endl;
                    } else {
                        adrPO poBaru = createElemenPO(kode, nama);
                        insertFirstPO(daftarPO, poBaru);

                        cout << "PO berhasil ditambahkan." << endl;
                    }
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 2 : Tambah trayek
            case 2: {
                string kodePO, noTrk, tujuan;
                int jam, kapasitas;

                judul("TAMBAH TRAYEK", 75);

                cout << "Kode PO               : ";
                cin >> kodePO;

                adrPO po = cariPO(daftarPO, kodePO);

                if (po != nullptr) {
                    cout << "Nomor Trayek          : ";
                    cin >> noTrk;

                    cout << "Tujuan                : ";
                    cin >> tujuan;


                cout << "Jam berangkat (menit) : ";

                if (!(cin >> jam)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Jam harus berupa angka!" << endl;
                } else {
                    cout << "Kapasitas             : ";

                    if (!(cin >> kapasitas)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Kapasitas harus berupa angka!" << endl;
                    } else if (jam < 0 || jam >= 1440 || kapasitas <= 0) {
                        cout << "Jam atau kapasitas tidak valid." << endl;
                    } else {
                        adrTrayek trkBaru =
                            createElemenTrayek(noTrk, tujuan, jam, kapasitas);

                        if (insertAkhirTrayek(daftarPO, po, trkBaru, tree)) {
                            cout << "Trayek berhasil ditambahkan." << endl;
                        } else {
                            delete trkBaru;
                        }
                    }
                }

                } else {
                    cout << "PO tidak ditemukan." << endl;
                }
                if (!pilihanKembali(-1)) pilih = 0;

                break;
            }

            // Kasus 3 : Tampilan semua PO dan Trayek
            case 3: {
                judul("DAFTAR PO DAN TRAYEK", 75);
                tampilkanSemuaPODanTrayek(daftarPO);

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 4 : Jadwal IN-Order BST
            case 4: {
                judul("JADWAL KEBERANGKATAN", 75);

                if (tree.root == nullptr) {
                    cout << "Belum ada jadwal trayek." << endl;
                } else {
                    inOrderTraversal(tree.root);
                }
                 if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 5: Cari rentang waktu
            case 5: {
                int awal, akhir;

                judul("PENCARIAN RENTANG WAKTU", 75);

                cout << "Jam awal (menit)  : ";

                if (!(cin >> awal)) {
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Jam awal harus berupa angka!" << endl;
                } else {
                    cout << "Jam akhir (menit) : ";

                    if (!(cin >> akhir)) {
                        cin.clear();
                        cin.ignore(10000, '\n');

                        cout << "Jam akhir harus berupa angka!" << endl;
                    } else if (awal < 0 || awal >= 1440 ||
                               akhir < 0 || akhir >= 1440 ||
                               awal > akhir) {

                        cout << "Rentang waktu tidak valid." << endl;
                    } else {
                        cariTrayekRentangWaktu(tree.root, awal, akhir);
                    }
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            //Kasus 6 : Batalkan Trayek
            case 6: {
                string kodePO, nomorTrayek;

                judul("PEMBATALAN TRAYEK", 75);

                cout << "Kode PO      : ";
                cin >> kodePO;

                adrPO po = cariPO(daftarPO, kodePO);

                if (po != nullptr) {
                    cout << "Nomor Trayek : ";

                    if (!(cin >> nomorTrayek)) {
                        cin.clear();
                        cin.ignore(10000, '\n');

                        cout << "Input nomor trayek tidak valid!" << endl;
                    } else {
                        deleteTrayek(tree, po, nomorTrayek);
                    }
                } else {
                    cout << "PO tidak ditemukan." << endl;
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            //Kasus 7 : Statistik
            case 7: {
                tampilkanPOTrayekTerbanyak(daftarPO);
                tampilkanTujuanTerpopuler(daftarPO);

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 8 : Fitur Trayek Alternatif
            case 8: {
                string kodeAsal, tujuan;

                judul("PENCARIAN TRAYEK ALTERNATIF", 75);

                cout << "Kode PO asal       : ";

                if (!(cin >> kodeAsal)) {
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Input kode PO tidak valid!" << endl;
                } else if (cariPO(daftarPO, kodeAsal) == nullptr) {
                    cout << "PO asal tidak ditemukan." << endl;
                } else {
                    cout << "Tujuan yang dicari : ";

                    if (!(cin >> tujuan)) {
                        cin.clear();
                        cin.ignore(10000, '\n');

                        cout << "Input tujuan tidak valid!" << endl;
                    } else {
                        cariTrayekAlternatifTujuan(
                            daftarPO, kodeAsal, tujuan
                        );
                    }
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 9 : Fitur Dekay Trayek
            case 9: {
                string noTrk;
                int tambahanMenit;

                judul("DELAY TRAYEK", 75);

                cout << "Nomor Trayek   : ";
                cin >> noTrk;

                adrTrayek t = cariTrayek(daftarPO, noTrk);

                if (t == nullptr) {
                    cout << "Trayek tidak ditemukan." << endl;
                } else {
                    cout << "Tambahan delay : ";

                    if (!(cin >> tambahanMenit)) {
                        cin.clear();
                        cin.ignore(10000, '\n');

                        cout << "Tambahan delay harus berupa angka!" << endl;
                    } else if (tambahanMenit <= 0 ||
                               t->info.jamBerangkat + tambahanMenit >= 1440) {

                        cout << "Waktu delay tidak valid." << endl;
                    } else {
                        delayTrayek(tree, daftarPO, noTrk, tambahanMenit);
                    }
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 10: Hapus PO
            case 10: {
                string kode;

                judul("HAPUS PERUSAHAAN OTOBUS", 75);

                cout << "Kode PO yang akan dihapus: ";

                if (!(cin >> kode)) {
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Input kode PO tidak valid!" << endl;
                } else {
                    deletePO(daftarPO, tree, kode);
                }

                if (!pilihanKembali(-1)) pilih = 0;
                break;
            }

            // Kasus 0 : Keluar dari halaman menu
            case 0: {
                judul("PROGRAM SELESAI", 75);
                cout << "Terima kasih telah menggunakan sistem Jadwal Bus AKAP." << endl;
                pilih = 0;
                break;
            }


            // DEFAULT: PILIHAN TIDAK VALID
            default: {
                cout << "Pilihan tidak tersedia. Silakan coba lagi." << endl;

                break;
            }
        }
}

// PROGRAM UTAMA //

// I.S. Program dijalankan.
// F.S. Data awal dibuat, menu dijalankan hingga pengguna memilih keluar, lalu program berakhir.
int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    ListPO daftarPO;
    TreeBST tree;

    createListPO(daftarPO);
    createTreeBST(tree);

    // DATA AWAL PO
    adrPO po1 = createElemenPO("PO01", "RosaliaIndah");
    adrPO po2 = createElemenPO("PO02", "SinarJaya");
    adrPO po3 = createElemenPO("PO03", "Budiman");

    insertFirstPO(daftarPO, po1);
    insertFirstPO(daftarPO, po2);
    insertFirstPO(daftarPO, po3);

    // DATA AWAL TRAYEK
    adrTrayek t1 = createElemenTrayek("TRK01", "Surabaya", 450, 44);
    adrTrayek t2 = createElemenTrayek("TRK02", "Semarang", 540, 40);
    adrTrayek t3 = createElemenTrayek("TRK03", "Yogyakarta", 615, 38);
    adrTrayek t4 = createElemenTrayek("TRK04", "Semarang", 780, 42);
    adrTrayek t5 = createElemenTrayek("TRK05", "Solo", 930, 40);

    insertAkhirTrayek(daftarPO, po1, t1, tree);
    insertAkhirTrayek(daftarPO, po1, t2, tree);
    insertAkhirTrayek(daftarPO, po1, t3, tree);
    insertAkhirTrayek(daftarPO, po2, t4, tree);
    insertAkhirTrayek(daftarPO, po3, t5, tree);


    int pilih = -1;

    while (pilih != 0) {
        tampilkanMenu("SISTEM JADWAL BUS AKAP");

        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');

            pilih = -1;

            cout << "Input harus berupa angka!" << endl;
            continue;
        }

        prosesPilihanMenu(pilih, daftarPO, tree);
    }

    return 0;
}
