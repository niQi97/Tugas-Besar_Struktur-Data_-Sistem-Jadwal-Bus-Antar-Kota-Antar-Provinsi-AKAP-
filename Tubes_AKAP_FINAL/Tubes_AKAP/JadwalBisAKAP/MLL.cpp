#include "MLL.h"
#include "BST.h"

// ( BUAT LIST & NODE )
// I.S. daftarPO terdefinisi.
// F.S. List PO diinisialisasi dalam keadaan kosong.
void createListPO(ListPO &daftarPO) {
   daftarPO.first = nullptr;
}

// I.S. kode dan nama PO tersedia.
// F.S. Menghasilkan elemen PO baru dengan list trayek dan next bernilai nullptr.
adrPO createElemenPO(string kode, string nama) {
    adrPO poBaru = new ElemenPO;
    poBaru->info.kode = kode;
    poBaru->info.nama = nama;
    poBaru->trayekPertama = nullptr;
    poBaru->next = nullptr;
    return poBaru;
}

// I.S. Data trayek tersedia.
// F.S. Menghasilkan elemen trayek baru dengan next bernilai nullptr.
adrTrayek createElemenTrayek(string nomorTrayek, string tujuan, int jamBerangkat, int kapasitas) {
    adrTrayek trayekBaru = new ElemenTrayek;
    trayekBaru->info.nomorTrayek = nomorTrayek;
    trayekBaru->info.tujuan = tujuan;
    trayekBaru->info.jamBerangkat = jamBerangkat;
    trayekBaru->info.kapasitas = kapasitas;
    trayekBaru->next = nullptr;
    return trayekBaru;
}

// ( CHECK LIST)
// I.S. daftarPO terdefinisi.
// F.S. Menghasilkan true jika list PO kosong, selain itu false.
bool apakahListPOKosong(ListPO daftarPO) {
    return (daftarPO.first == nullptr);
}

// I.S. po dapat bernilai nullptr atau menunjuk elemen PO.
// F.S. Menghasilkan true jika PO tidak memiliki trayek, selain itu false.
bool apakahTrayekPOKosong(adrPO po) {
    bool kosong = true;
    if (po != nullptr && po->trayekPertama != nullptr) {
        kosong = false;
    }
    return kosong;
}

// (MASUKAN DATA)
// I.S. daftarPO terdefinisi dan poBaru menunjuk elemen PO yang akan ditambahkan.
// F.S. poBaru ditambahkan pada posisi pertama list PO.
void insertFirstPO(ListPO &daftarPO, adrPO poBaru) {
    if (poBaru != nullptr) {
        poBaru->next = daftarPO.first;
        daftarPO.first = poBaru;
    }
}


// I.S. PO, trayek baru, daftar PO, dan BST terdefinisi.
// F.S. Jika data valid dan nomor trayek belum digunakan, trayek ditambahkan di akhir list child dan dimasukkan ke BST; jika tidak, struktur data tidak berubah.
bool insertAkhirTrayek(ListPO daftarPO,adrPO po,adrTrayek trayekBaru,TreeBST &tree){
    if (po == nullptr || trayekBaru == nullptr) {
        return false;
    }

    if (cariTrayek(daftarPO, trayekBaru->info.nomorTrayek) != nullptr) {
        cout << "Nomor trayek sudah digunakan." << endl;
        return false;
    }

    if (cekBentrok(tree, trayekBaru->info.jamBerangkat, nullptr)){
            cout << "PERINGATAN: Jadwal trayek berdekatan dengan jadwal lain!" << endl;
    }
    if (po->trayekPertama == nullptr) {
        po->trayekPertama = trayekBaru;
    } else {
        adrTrayek penunjuk = po->trayekPertama;

        while (penunjuk->next != nullptr) {
            penunjuk = penunjuk->next;
        }

        penunjuk->next = trayekBaru;
    }
    insertBST(tree, trayekBaru);

    return true;
}

// (SEARCH DATA)
// I.S. daftarPO dan kode PO yang dicari tersedia.
// F.S. Menghasilkan alamat PO dengan kode yang sesuai atau nullptr jika tidak ditemukan.
adrPO cariPO(ListPO daftarPO, string kode){
    adrPO penunjuk = daftarPO.first;
    adrPO hasil = nullptr;
    while (penunjuk != nullptr && hasil == nullptr) {
        if (penunjuk->info.kode == kode) {
            hasil = penunjuk;
        }
        penunjuk = penunjuk->next;
    }
    return hasil;
}

// I.S. po dan nomor trayek tersedia.
// F.S. Menghasilkan alamat trayek yang sesuai pada PO tersebut atau nullptr jika tidak ditemukan.
adrTrayek cariTrayekPadaPO(adrPO po, string nomorTrayek) {
    adrTrayek hasil = nullptr;
    if (po != nullptr) {
        adrTrayek penunjuk = po->trayekPertama;
        while (penunjuk != nullptr && hasil == nullptr) {
            if (penunjuk->info.nomorTrayek == nomorTrayek) {
                hasil = penunjuk;
            }
            penunjuk = penunjuk->next;
        }
    }
    return hasil;
}

// I.S. daftarPO dan nomor trayek tersedia.
// F.S. Menghasilkan alamat trayek yang sesuai pada seluruh list atau nullptr jika tidak ditemukan.
adrTrayek cariTrayek(ListPO daftarPO, string nomorTrayek){
    adrPO po = daftarPO.first;
    adrTrayek hasil = nullptr;

    while (po != nullptr && hasil == nullptr) {
        hasil = cariTrayekPadaPO(po, nomorTrayek);
        po = po->next;
    }

    return hasil;
}

// (DELETE DATA)

// I.S. tree, PO, dan nomor trayek terdefinisi.
// F.S. Jika trayek ditemukan, referensinya dihapus dari BST lalu elemen trayek dihapus dari list child; jika tidak ditemukan, data tetap.
void deleteTrayek(TreeBST &tree, adrPO po, string nomorTrayek){

    if (po == nullptr) {
        return;
    }

    adrTrayek hapus = cariTrayekPadaPO(po, nomorTrayek);

    if (hapus == nullptr) {
        cout << "Trayek tidak ditemukan." << endl;
        return;
    }
    deleteBST(tree, hapus);

    if (hapus == po->trayekPertama) {
        po->trayekPertama = hapus->next;
    } else {
        adrTrayek prev = po->trayekPertama;

        while (prev->next != hapus) {
            prev = prev->next;
        }

        prev->next = hapus->next;
    }
    delete hapus;

    cout << "Trayek berhasil dihapus." << endl;
}

// I.S. daftarPO, tree, dan kode PO terdefinisi.
// F.S. Jika PO ditemukan, seluruh trayeknya dihapus dari BST dan list child, kemudian elemen PO dihapus dari list parent.
void deletePO(ListPO &daftarPO,TreeBST &tree,string kode){

    adrPO hapus = cariPO(daftarPO, kode);
    if (hapus == nullptr) {
        cout << "PO tidak ditemukan." << endl;
        return;
    }

    adrTrayek t = hapus->trayekPertama;
    while (t != nullptr) {
        adrTrayek temp = t;
        t = t->next;

        deleteBST(tree, temp);
        delete temp;
    }
    if (hapus == daftarPO.first) {
        daftarPO.first = hapus->next;
    } else {
        adrPO prev = daftarPO.first;

        while (prev->next != hapus) {
            prev = prev->next;
        }

        prev->next = hapus->next;
    }
    delete hapus;
    cout << "PO dan seluruh trayeknya berhasil dihapus." << endl;
}


// (DISPLAY & COUNT DATA)
// I.S. Nilai menit tersedia.
// F.S. Menghasilkan representasi waktu dalam format HH:MM.
string ubahMenitKeJam(int menit) {
    if (menit < 0) {
        menit = 0;
    }
    int jam = (menit / 60) % 24;
    int sisaMenit = menit % 60;
    string teksJam = (jam < 10 ? "0" : "") + to_string(jam);
    string teksMenit = (sisaMenit < 10 ? "0" : "") + to_string(sisaMenit);
    return teksJam + ":" + teksMenit;
}

// I.S. daftarPO terdefinisi.
// F.S. Seluruh data PO beserta trayeknya ditampilkan ke layar.
void tampilkanSemuaPODanTrayek(ListPO daftarPO) {
    if (apakahListPOKosong(daftarPO)) {
        cout << "Data PO masih kosong." << endl;
    } else {
        adrPO po = daftarPO.first;
        while (po != nullptr) {
            cout << "PO [" << po->info.kode << "] " << po->info.nama
                 << " (Jumlah Trayek: " << hitungJumlahTrayekPO(po) << ")" << endl;
            if (apakahTrayekPOKosong(po)) {
                cout << "  -> Belum ada trayek." << endl;
            } else {
                adrTrayek trayek = po->trayekPertama;
                while (trayek != nullptr) {
                    cout << "  -> Trayek " << trayek->info.nomorTrayek
                         << " | Tujuan: " << trayek->info.tujuan
                         << " | Jam: " << ubahMenitKeJam(trayek->info.jamBerangkat)
                         << " (" << trayek->info.jamBerangkat << " mnt)"
                         << " | Kapasitas: " << trayek->info.kapasitas << endl;
                    trayek = trayek->next;
                }
            }
            po = po->next;
        }
    }
}

// I.S. po terdefinisi atau nullptr.
// F.S. Menghasilkan jumlah trayek yang dimiliki PO.
int hitungJumlahTrayekPO(adrPO po) {
    int jumlah = 0;
    if (po != nullptr) {
        adrTrayek penunjuk = po->trayekPertama;
        while (penunjuk != nullptr) {
            jumlah++;
            penunjuk = penunjuk->next;
        }
    }
    return jumlah;
}


// I.S. daftarPO terdefinisi.
// F.S. Menghasilkan jumlah seluruh trayek pada semua PO.
int hitungTotalTrayek(ListPO daftarPO) {
    int total = 0;
    adrPO po = daftarPO.first;

    while (po != nullptr) {
        total = total + hitungJumlahTrayekPO(po);
        po = po->next;
    }

    return total;
}

// I.S. daftarPO terdefinisi.
// F.S. Menghasilkan jumlah elemen PO pada list parent.
int hitungJumlahPO(ListPO daftarPO) {
    int total = 0;
    adrPO po = daftarPO.first;

    while (po != nullptr) {
        total++;
        po = po->next;
    }

    return total;
}

//FITUR (Trayek Alternatif )
// I.S. daftarPO, kode PO asal, dan tujuan pencarian tersedia.
// F.S. Menampilkan trayek dengan tujuan yang sama dari PO selain PO asal, atau pesan jika tidak ditemukan.
void cariTrayekAlternatifTujuan(ListPO daftarPO,string kodePOAsal,string tujuanDicari){
    adrPO po = daftarPO.first;
    bool ditemukan = false;

    while (po != nullptr) {
        if (po->info.kode != kodePOAsal) {
            adrTrayek trayek = po->trayekPertama;
            while (trayek != nullptr) {
                if (trayek->info.tujuan == tujuanDicari) {
                    cout << "PO: " << po->info.nama << endl;
                    cout << "Kode PO: " << po->info.kode << endl;
                    cout << "Nomor Trayek: "
                         << trayek->info.nomorTrayek << endl;
                    cout << "Tujuan: "
                         << trayek->info.tujuan << endl;
                    cout << "Jam: "
                         << ubahMenitKeJam(
                             trayek->info.jamBerangkat
                         ) << endl;

                    cout << "----------------------" << endl;

                    ditemukan = true;
                }
                trayek = trayek->next;
            }
        }
        po = po->next;
    }

    if (!ditemukan) {
        cout << "Tidak ada trayek alternatif." << endl;
    }
}
