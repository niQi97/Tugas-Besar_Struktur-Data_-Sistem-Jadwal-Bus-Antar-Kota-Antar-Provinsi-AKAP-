#include "MLL.h"
#include "BST.h"

// ( BUAT LIST & NODE )
void createListPO(ListPO &daftarPO) {
   daftarPO.first = nullptr;
}

adrPO createElemenPO(string kode, string nama) {
    adrPO poBaru = new ElemenPO;
    poBaru->info.kode = kode;
    poBaru->info.nama = nama;
    poBaru->trayekPertama = nullptr;
    poBaru->next = nullptr;
    return poBaru;
}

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
bool apakahListPOKosong(ListPO daftarPO) {
    return (daftarPO.first == nullptr);
}

bool apakahTrayekPOKosong(adrPO po) {
    bool kosong = true;
    if (po != nullptr && po->trayekPertama != nullptr) {
        kosong = false;
    }
    return kosong;
}

// (MASUKAN DATA)
void insertFirstPO(ListPO &daftarPO, adrPO poBaru) {
    if (poBaru != nullptr) {
        poBaru->next = daftarPO.first;
        daftarPO.first = poBaru;
    }
}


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


int hitungTotalTrayek(ListPO daftarPO) {
    int total = 0;
    adrPO po = daftarPO.first;

    while (po != nullptr) {
        total = total + hitungJumlahTrayekPO(po);
        po = po->next;
    }

    return total;
}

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
