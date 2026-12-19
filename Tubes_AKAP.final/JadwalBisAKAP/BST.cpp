#include "BST.h"

// (BUAT LIST)
void createTreeBST(TreeBST &tree){
    tree.root = nullptr;
}

// (BUAT SATU NODE BST)
adrBST createNodeBST(adrTrayek trayek){

    adrBST node = new NodeBST;
    node->dataTrayek = trayek;
    node->left = nullptr;
    node->right = nullptr;

    return node;
}

// (MEMASUKAN)
void insertBST(TreeBST &tree, adrTrayek trayek) {
    adrBST nodeBaru = createNodeBST(trayek);

    if (tree.root == nullptr) {
        tree.root = nodeBaru;
    }
    else {
        adrBST bantu = tree.root;
        adrBST parent = nullptr;

        while (bantu != nullptr) {
            parent = bantu;

            if (lebihKecil(trayek, bantu->dataTrayek)) {
                bantu = bantu->left;
            }
            else {
                bantu = bantu->right;
            }
        }

        if (lebihKecil(trayek, parent->dataTrayek)) {
            parent->left = nodeBaru;
        }
        else {
            parent->right = nodeBaru;
        }
    }
}

// (Menampilkan berdasarkan in order transversal)
void inOrderTraversal(adrBST root) {
    if (root != nullptr) {
        inOrderTraversal(root->left);

        cout << root->dataTrayek->info.nomorTrayek << " | ";
        cout << root->dataTrayek->info.tujuan << " | ";
        cout << ubahMenitKeJam(root->dataTrayek->info.jamBerangkat)<< " | ";
        cout << root->dataTrayek->info.kapasitas ;
        cout << endl;

        inOrderTraversal(root->right);
    }
}

// (NYARI TRAYEK BERDASARKAN RENTANG WAKTU)
void cariTrayekRentangWaktu(adrBST root, int jamAwal, int jamAkhir) {
    if (root != nullptr) {

        cariTrayekRentangWaktu(root->left, jamAwal, jamAkhir);

        int jam = root->dataTrayek->info.jamBerangkat;

        if (jam >= jamAwal && jam <= jamAkhir) {
            cout << root->dataTrayek->info.nomorTrayek << " | ";
            cout << root->dataTrayek->info.tujuan << " | ";
            cout << ubahMenitKeJam(jam) << " | ";
            cout << root->dataTrayek->info.kapasitas << endl;

        }

        cariTrayekRentangWaktu(root->right, jamAwal, jamAkhir);
    }
}

// ( DELETE BST)
// fungsi bantu  delete
adrBST cariNodeTerkecil(adrBST root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

adrBST hapusNodeBST(adrBST root, adrTrayek trayek) {
    if (root == nullptr) {
        return nullptr;
    }

    if (root->dataTrayek == trayek) {

        // Kondisi 1:ga punya anak
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }

        // Kondisi 2: cuma punya anak 2 di kanan
        else if (root->left == nullptr) {
            adrBST temp = root->right;
            delete root;
            return temp;
        }

        // Kondisi 2: cuma punya anak 1 di kiri
        else if (root->right == nullptr) {
            adrBST temp = root->left;
            delete root;
            return temp;
        }

        // Kondisi 3: anak nya 2
        else {
            adrBST pengganti = cariNodeTerkecil(root->right);

            root->dataTrayek = pengganti->dataTrayek;

            root->right = hapusNodeBST(
                root->right,
                pengganti->dataTrayek
            );
        }
    }
    else if (lebihKecil(trayek, root->dataTrayek)) {
        root->left = hapusNodeBST(root->left, trayek);
    }
    else {
        root->right = hapusNodeBST(root->right, trayek);
    }

    return root;
}

// fungsi utama delete
void deleteBST(TreeBST &tree, adrTrayek trayek) {
    tree.root = hapusNodeBST(tree.root, trayek);
}

//fungsi bantu pembanding
bool lebihKecil(adrTrayek a, adrTrayek b) {
    if (a->info.jamBerangkat < b->info.jamBerangkat) {
        return true;
    }
    else if (a->info.jamBerangkat > b->info.jamBerangkat) {
        return false;
    }
    else {
        return a->info.nomorTrayek < b->info.nomorTrayek;
    }
}

//FITUR (DELAY TRAYEK)
bool delayTrayek(TreeBST &tree,ListPO daftarPO,string nomorTrayek,int tambahanMenit){
    adrTrayek trayek = cariTrayek(daftarPO, nomorTrayek);

    if (trayek == nullptr) {
        cout << "Trayek tidak ditemukan." << endl;
        return false;
    }

    if (tambahanMenit <= 0) {
        cout << "Tambahan delay harus lebih dari 0 menit." << endl;
        return false;
    }

    if (trayek->info.jamBerangkat + tambahanMenit >= 1440) {
        cout << "Waktu delay melebihi batas satu hari." << endl;
        return false;
    }

    if (cekBentrok(tree, trayek->info.jamBerangkat + tambahanMenit, trayek)) {cout << "PERINGATAN: Jadwal setelah delay berdekatan dengan jadwal lain!" << endl;
    }

    deleteBST(tree, trayek);
    trayek->info.jamBerangkat += tambahanMenit;
    insertBST(tree, trayek);

    cout << "Delay berhasil ditambahkan." << endl;
    cout << "Jam keberangkatan baru: "
         << ubahMenitKeJam(trayek->info.jamBerangkat)
         << endl;

    return true;
}

//FITUR (CEK BENTROK)
//Fungsi pembantu cek bentrok
bool cekBentrokSubtree(adrBST p, int jamBerangkat, adrTrayek trayekDiabaikan) {
    if (p == nullptr) {
        return false;
    }

    int selisih = p->dataTrayek->info.jamBerangkat - jamBerangkat;

    if (selisih < 0) {
        selisih = selisih * -1;
    }

    if (p->dataTrayek != trayekDiabaikan && selisih < 30) {
        return true;
    }

    return cekBentrokSubtree(p->left, jamBerangkat, trayekDiabaikan) ||
           cekBentrokSubtree(p->right, jamBerangkat, trayekDiabaikan);
}

//Fungsi utama cek bentrok
bool cekBentrok(TreeBST tree, int jamBerangkat, adrTrayek trayekDiabaikan) {
    adrBST p = tree.root;

    // Jika BST kosong, tidak ada jadwal bentrok
    if (p == nullptr) {
        return false;
    }

    int selisih = p->dataTrayek->info.jamBerangkat - jamBerangkat;

    if (selisih < 0) {
        selisih = selisih * -1;
    }

    // Cek apakah ada trayek lain dengan selisih kurang dari 30 menit
    if (p->dataTrayek != trayekDiabaikan && selisih < 30) {
        return true;
    }

    // Periksa subtree kiri dan kanan
    return cekBentrokSubtree(p->left, jamBerangkat, trayekDiabaikan) ||
           cekBentrokSubtree(p->right, jamBerangkat, trayekDiabaikan);
}


