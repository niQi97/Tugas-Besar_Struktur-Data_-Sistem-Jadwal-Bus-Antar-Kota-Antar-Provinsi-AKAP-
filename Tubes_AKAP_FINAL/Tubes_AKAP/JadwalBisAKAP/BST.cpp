#include "BST.h"

// (BUAT LIST)
// I.S. tree terdefinisi.
// F.S. Root BST diinisialisasi nullptr.
void createTreeBST(TreeBST &tree){
    tree.root = nullptr;
}

// (BUAT SATU NODE BST)
// I.S. trayek menunjuk elemen trayek yang valid.
// F.S. Menghasilkan node BST baru yang menyimpan alamat trayek dan memiliki left serta right nullptr.
adrBST createNodeBST(adrTrayek trayek){

    adrBST node = new NodeBST;
    node->dataTrayek = trayek;
    node->left = nullptr;
    node->right = nullptr;

    return node;
}

// (MEMASUKAN)
// I.S. tree terdefinisi dan trayek menunjuk elemen trayek yang akan dimasukkan.
// F.S. Node baru ditempatkan sesuai urutan jam keberangkatan dan nomor trayek.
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
// I.S. root menunjuk akar subtree atau nullptr.
// F.S. Data trayek pada subtree ditampilkan secara InOrder.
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
// I.S. root menunjuk akar subtree atau nullptr; jamAwal dan jamAkhir merupakan batas waktu pencarian.
// F.S. Semua trayek dalam rentang waktu ditampilkan secara terurut.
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
// I.S. root menunjuk akar subtree atau nullptr.
// F.S. Menghasilkan alamat node dengan nilai terkecil pada subtree atau nullptr.
adrBST cariNodeTerkecil(adrBST root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// I.S. root menunjuk akar subtree dan trayek adalah data yang akan dihapus.
// F.S. Menghasilkan root subtree setelah node yang menyimpan trayek dihapus.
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
// I.S. tree dan alamat trayek terdefinisi.
// F.S. Node BST yang menyimpan alamat trayek dihapus dan root diperbarui.
void deleteBST(TreeBST &tree, adrTrayek trayek) {
    tree.root = hapusNodeBST(tree.root, trayek);
}

//fungsi bantu pembanding
// I.S. a dan b menunjuk elemen trayek yang valid.
// F.S. Menghasilkan true jika a mendahului b berdasarkan jam keberangkatan, lalu nomor trayek.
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
// I.S. tree, daftarPO, nomor trayek, dan tambahan menit tersedia.
// F.S. Jika trayek ditemukan dan penambahan waktu valid, waktu keberangkatan diperbarui dan node dimasukkan kembali ke BST; menghasilkan true jika berhasil.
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
// I.S. p menunjuk akar subtree atau nullptr, jamBerangkat adalah waktu yang diperiksa, dan trayekDiabaikan adalah trayek yang tidak ikut dibandingkan.
// F.S. Menghasilkan true jika ditemukan trayek lain dengan selisih waktu kurang dari 30 menit.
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
// I.S. tree dan waktu keberangkatan tersedia; trayekDiabaikan dapat nullptr.
// F.S. Menghasilkan true jika terdapat trayek lain dengan selisih waktu kurang dari 30 menit.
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


