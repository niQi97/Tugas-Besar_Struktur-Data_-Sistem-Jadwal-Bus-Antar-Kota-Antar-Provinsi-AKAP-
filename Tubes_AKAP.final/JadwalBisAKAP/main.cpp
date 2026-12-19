#include "MLL.h"
#include "BST.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

//Fungsi bantu buat tampilannya
void garis() {
    cout << "===========================================================================" << endl;
}

void judul(string teks) {
    cout << endl;
    garis();
    cout << "                    " << teks << endl;
    garis();
}

void tampilkanHeaderTrayek() {
    cout << left
         << setw(12) << "Kode PO"
         << setw(18) << "Nama PO"
         << setw(14) << "No Trayek"
         << setw(18) << "Tujuan"
         << setw(10) << "Jam"
         << setw(10) << "Kapasitas" << endl;
    garis();
}

//Keluar dari menu
void pilihanKembali() {
    int pilihan = -1;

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
        exit(0);
    }
}

// Fungsi bantu buat statistik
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

    judul("PO DENGAN TRAYEK TERBANYAK");

    cout << left
         << setw(15) << "Kode PO"
         << setw(25) << "Nama PO"
         << setw(15) << "Jumlah Trayek" << endl;

    garis();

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

    garis();
}

// Menampilkan tujuan paling populer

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
void tampilkanMenu() {
    judul("SISTEM JADWAL BUS AKAP");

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

    garis();
    cout << "Pilih menu: ";
}

// PROGRAM UTAMA //

int main() {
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
        tampilkanMenu();

        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');

            pilih = -1;

            cout << "Input harus berupa angka!" << endl;
            continue;
        }

        switch (pilih) {

            //Kasus 1 : Tambah PO
            case 1: {
                string kode, nama;

                judul("TAMBAH PERUSAHAAN OTOBUS");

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

                pilihanKembali();
                break;
            }

            // Kasus 2 : Tambah trayek
            case 2: {
                string kodePO, noTrk, tujuan;
                int jam, kapasitas;

                judul("TAMBAH TRAYEK");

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
                pilihanKembali();

                break;
            }

            // Kasus 3 : Tampilan semua PO dan Trayek
            case 3: {
                judul("DAFTAR PO DAN TRAYEK");
                tampilkanSemuaPODanTrayek(daftarPO);

                pilihanKembali();
                break;
            }

            // Kasus 4 : Jadwal IN-Order BST
            case 4: {
                judul("JADWAL KEBERANGKATAN");

                if (tree.root == nullptr) {
                    cout << "Belum ada jadwal trayek." << endl;
                } else {
                    inOrderTraversal(tree.root);
                }
                 pilihanKembali();
                break;
            }

            // Kasus 5: Cari rentang waktu
            case 5: {
                int awal, akhir;

                judul("PENCARIAN RENTANG WAKTU");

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

                pilihanKembali();
                break;
            }

            //Kasus 6 : Batalkan Trayek
            case 6: {
                string kodePO, nomorTrayek;

                judul("PEMBATALAN TRAYEK");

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

                pilihanKembali();
                break;
            }

            //Kasus 7 : Statistik
            case 7: {
                tampilkanPOTrayekTerbanyak(daftarPO);
                tampilkanTujuanTerpopuler(daftarPO);

                pilihanKembali();
                break;
            }

            // Kasus 8 : Fitur Trayek Alternatif
            case 8: {
                string kodeAsal, tujuan;

                judul("PENCARIAN TRAYEK ALTERNATIF");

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

                pilihanKembali();
                break;
            }

            // Kasus 9 : Fitur Dekay Trayek
            case 9: {
                string noTrk;
                int tambahanMenit;

                judul("DELAY TRAYEK");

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

                pilihanKembali();
                break;
            }

            // Kasus 10: Hapus PO
            case 10: {
                string kode;

                judul("HAPUS PERUSAHAAN OTOBUS");

                cout << "Kode PO yang akan dihapus: ";

                if (!(cin >> kode)) {
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Input kode PO tidak valid!" << endl;
                } else {
                    deletePO(daftarPO, tree, kode);
                }

                pilihanKembali();
                break;
            }

            // Kasus 0 : Keluar dari halaman menu
            case 0: {
                judul("PROGRAM SELESAI");
                cout << "Terima kasih telah menggunakan sistem Jadwal Bus AKAP." << endl;

                break;
            }


            // DEFAULT: PILIHAN TIDAK VALID
            default: {
                cout << "Pilihan tidak tersedia. Silakan coba lagi." << endl;

                break;
            }
        }
    }

    return 0;
}
