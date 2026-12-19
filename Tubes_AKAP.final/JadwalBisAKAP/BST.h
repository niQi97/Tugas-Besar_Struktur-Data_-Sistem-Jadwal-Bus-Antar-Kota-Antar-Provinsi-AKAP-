#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include "MLL.h"

typedef struct NodeBST* adrBST;

// (BUAT STRUTUR TREE)
struct NodeBST{
    adrTrayek dataTrayek;
    adrBST left;
    adrBST right;
};

struct TreeBST{
    adrBST root;
};

// (BUAT LIST)
void createTreeBST(TreeBST &tree);

// (BUAT SATU NODE BST)
adrBST createNodeBST(adrTrayek trayek);

// (MEMASUKAN BST)
void insertBST(TreeBST &tree, adrTrayek trayek);

// (MENAMPILKAN BERDASAR IN ORDER TRANSVERSAL)
void inOrderTraversal(adrBST root);

// (NYARI TRAYEK BERDASARKAN RENTANG WAKTU)
void cariTrayekRentangWaktu(adrBST root, int jamAwal, int jamAkhir);

// (DELETE BST)
void deleteBST(TreeBST &tree, adrTrayek trayek);
adrBST cariNodeTerkecil(adrBST root); // fungsi bantu delete
adrBST hapusNodeBST(adrBST root, adrTrayek trayek);

//fungsi bantu pembanding
bool lebihKecil(adrTrayek a, adrTrayek b);


//FITUR TAMBAHAN
bool delayTrayek(TreeBST &tree, ListPO daftarPO,string nomorTrayek, int tambahanMenit);
bool cekBentrokSubtree(adrBST p, int jamBerangkat, adrTrayek trayekDiabaikan);
bool cekBentrok(TreeBST tree, int jamBerangkat, adrTrayek trayekDiabaikan);
#endif // BST_H_INCLUDED
