#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

//(Deklarsi Pointer)
typedef struct ElemenTrayek* adrTrayek;
typedef struct ElemenPO* adrPO;

//(Data PO (parent)
struct InfoPO {
    string kode;
    string nama;
};

// (Data si child Trayek bisnya)
struct InfoTrayek {
    string nomorTrayek;
    string tujuan;
    int jamBerangkat;
    int kapasitas;
};

// (Elemen child Trayek)
struct ElemenTrayek {
    InfoTrayek info;
    adrTrayek next;
};

// (Elemen si parent PO (memegang list trayek miliknya))
struct ElemenPO {
    InfoPO info;
    adrPO next;
    adrTrayek trayekPertama;
};

// (List parent PO)
struct ListPO {
    adrPO first;
};

struct TreeBST;

// (Buat list)
void createListPO(ListPO &daftarPO);
adrPO createElemenPO(string kode, string nama);
adrTrayek createElemenTrayek(string nomorTrayek, string tujuan,int jamBerangkat, int kapasitas);

// (Check data)
bool apakahListPOKosong(ListPO daftarPO);
bool apakahTrayekPOKosong(adrPO po);

// (Memasukan data)
void insertFirstPO(ListPO &daftarPO, adrPO poBaru);
bool insertAkhirTrayek(ListPO daftarPO,adrPO po,adrTrayek trayekBaru,TreeBST &tree);

// (Search data)
adrPO cariPO(ListPO daftarPO, string kode);
adrTrayek cariTrayekPadaPO(adrPO po, string nomorTrayek);
adrTrayek cariTrayek(ListPO daftarPO, string nomorTrayek);

// (Delete data)
void deleteTrayek(TreeBST &tree, adrPO po, string nomorTrayek);
void deletePO(ListPO &daftarPO,TreeBST &tree,string kode);

// (Display & count data)
string ubahMenitKeJam(int menit);
void tampilkanSemuaPODanTrayek(ListPO daftarPO);
int hitungJumlahTrayekPO(adrPO po);
int hitungTotalTrayek(ListPO daftarPO);
int hitungJumlahPO(ListPO daftarPO);


//FITUR (Trayek Alternatif dengan tujuan yg sama)
void cariTrayekAlternatifTujuan(ListPO daftarPO,string kodePOAsal,string tujuanDicari);

#endif // MLL_H_INCLUDED
