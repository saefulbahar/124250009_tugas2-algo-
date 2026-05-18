#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

struct Karyawan {
    int nip;
    string nama;
    string divisi;
    string status;

    Karyawan* left;
    Karyawan* right;
};

struct Riwayat {
    string aksi;
    int nip;
};

Karyawan* root = NULL;
queue<int> antrianCuti;

// stuck untuk undo
stack<Riwayat> undoStack;

/// buat node baru
Karyawan* buatNode(int nip, string nama, string divisi) {
    Karyawan* baru = new Karyawan();

    baru->nip = nip;
    baru->nama = nama;
    baru->divisi = divisi;
    baru->status = "tidak cuti";

    baru->left = NULL;
    baru->right = NULL;

    return baru;
}
// tambah karyawan ke bst
Karyawan* tambahKaryawan(Karyawan* root, int nip, string nama, string divisi) {

    if (root == NULL) {
        cout << "data karyawan berhasil ditambahkan" << endl;
        return buatNode(nip, nama, divisi);
    }

    if (nip < root->nip) {
        root->left = tambahKaryawan(root->left, nip, nama, divisi);
    }
    else if (nip > root->nip) {
        root->right = tambahKaryawan(root->right, nip, nama, divisi);
    }
    else {
        cout << "nip sudah digunakan" << endl;
    }

    return root;
}
Karyawan* cariKaryawan(Karyawan* root, int nip) {

    if (root == NULL || root->nip == nip) {
        return root;
    }

    if (nip < root->nip) {
        return cariKaryawan(root->left, nip);
    }

    return cariKaryawan(root->right, nip);
}
// tampil data karyawan
void tampilKaryawan(Karyawan* root) {

    if (root == NULL) {
        return;
    }

    tampilKaryawan(root->left);

    cout << "nip    : " << root->nip << endl;
    cout << "nama   : " << root->nama << endl;
    cout << "divisi : " << root->divisi << endl;
    cout << "status : " << root->status << endl;
    cout << "==============================" << endl;

    tampilKaryawan(root->right);
}

// pengajuan cuti
void pengajuanCuti() {

    int nip;

    cout << "masukan nip karyawan : ";
    cin >> nip;

    Karyawan* karyawan = cariKaryawan(root, nip);

    if (karyawan == NULL) {
        cout << "karyawan tidak ditemukan!" << endl;
        return;
    }
// jika belum cuti
    if (karyawan->status == "tidak cuti") {

        karyawan->status = "cuti";

        Riwayat data;
        data.aksi = "pengajuan";
        data.nip = nip;

        undoStack.push(data);

        cout << "pengajuan cuti berhasil" << endl;
    }
    else {

        // masuk antria queue
        antrianCuti.push(nip);

        cout << "karyawan sedang cuti, pengajuan masuk ke dalam antrian" << endl;
    }
}
// selesai cuti
void selesaiCuti() {

    int nip;

    cout << "masukkan nip karyawan : ";
    cin >> nip;

    Karyawan* karyawan = cariKaryawan(root, nip);

    if (karyawan == NULL) {
        cout << "karyawan tidak ditemukan!" << endl;
        return;
    }

    if (karyawan->status == "cuti") {

        karyawan->status = "tidak cuti";

        Riwayat data;
        data.aksi = "selesai";
        data.nip = nip;

        undoStack.push(data);

        cout << "Cuti berhasil diselesaikan" << endl;
        // proses antrian berikutnya
        
        if (!antrianCuti.empty()) {

            int nipAntrian = antrianCuti.front();
            antrianCuti.pop();

            Karyawan* nextKaryawan = cariKaryawan(root, nipAntrian);

            if (nextKaryawan != NULL) {
                nextKaryawan->status = "Cuti";

                cout << "Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;
            }
        }
    }
    else {
        cout << "karyawan sedang tifak cuti" << endl;
    }
}

// cari node minimum bst
Karyawan* cariMin(Karyawan* root) {

    while (root != NULL && root->left != NULL) {
        root = root->left;
    }

    return root;
}
// hapus node bst
Karyawan* hapusKaryawan(Karyawan* root, int nip) {

    if (root == NULL) {
        return root;
    }

    if (nip < root->nip) {
        root->left = hapusKaryawan(root->left, nip);
    }
    else if (nip > root->nip) {
        root->right = hapusKaryawan(root->right, nip);
    }
    else {

        if (root->left == NULL) {

            Karyawan* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {

            Karyawan* temp = root->left;
            delete root;
            return temp;
        }
        Karyawan* temp = cariMin(root->right);

        root->nip = temp->nip;
        root->nama = temp->nama;
        root->divisi = temp->divisi;
        root->status = temp->status;

        root->right = hapusKaryawan(root->right, temp->nip);
    }

    return root;
}

// proses hapus karyawan
void prosesHapusKaryawan() {

    int nip;

    cout << "masukin nip karyawan yang mau di hapus : ";
    cin >> nip;

    Karyawan* cek = cariKaryawan(root, nip);

    if (cek == NULL) {
        cout << "karyawan ga di temuin!" << endl;
    }
    else {

        root = hapusKaryawan(root, nip);

        cout << "Data karyawan berhasil dihapus" << endl;
    }
}

// udno aksi terahir
void undoAksi() {

    if (undoStack.empty()) {

        cout << "Tidak ada aksi untuk di-undo" << endl;
        return;
    }

    Riwayat terakhir = undoStack.top();
    undoStack.pop();

    Karyawan* karyawan = cariKaryawan(root, terakhir.nip);

    if (karyawan == NULL) {
        cout << "karyawan tidak ditemukan!" << endl;
        return;
    }

    // undo pengajuan
    if (terakhir.aksi == "pengajuan") {

        karyawan->status = "tidak cuti";

        cout << "undo: status cuti karyawan dibatalkan" << endl;
    }

    // undo selsai cuti
    else if (terakhir.aksi == "selesai") {

        karyawan->status = "Cuti";

        cout << "undo: status cuti karyawan dikembalikan menjadi cuti" << endl;
    }
}

// tampilkan antrian cuti
void tampilAntrian() {

    if (antrianCuti.empty()) {

        cout << "Antrian kosong" << endl;
        return;
    }

    queue<int> temp = antrianCuti;

    while (!temp.empty()) {

        int nip = temp.front();
        temp.pop();

        Karyawan* karyawan = cariKaryawan(root, nip);

        if (karyawan != NULL) {
            cout << karyawan->nama
                 << " menunggu giliran cuti" << endl;
        }
    }
}

// ini menu utamanaya di sini kita main
int main() {

    int pilihan;

    do {

        cout << endl;
        cout << "==================================================" << endl;
        cout << "   SISTEM PENGELOLAAN CUTI PT SYUDUDU ABAH GUFRON" << endl;
        cout << "==================================================" << endl;
        cout << "1. tambah data karyawan" << endl;
        cout << "2. tampilkan data karyawan" << endl;
        cout << "3. ajukan cuti" << endl;
        cout << "4. selesaikan cuti" << endl;
        cout << "5. hapus data karyawan" << endl;
        cout << "6. undo aktivitas terakhir" << endl;
        cout << "7. lihat antrian cuti" << endl;
        cout << "0. keluar program" << endl;
        cout << "========================================" << endl;
        cout << "masukkan pilihan menunya boos : ";
        cin >> pilihan;

        switch (pilihan) {
         // tambah karyawan
         
            case 1: {

                int nip;
                string nama;
                string divisi;

                cout << "masukkan nip    : ";
                cin >> nip;

                cin.ignore();

                cout << "masukan nama   : ";
                getline(cin, nama);

                cout << "masukan divisi : ";
                getline(cin, divisi);

                root = tambahKaryawan(root, nip, nama, divisi);

                break;
            }

            // tampil karyawan
            case 2: {

                if (root == NULL) {
                    cout << "data karyawan masih kosong coba tambahkan dulu biar ada" << endl;
                }
                else {
                    tampilKaryawan(root);
                }

                break;
            }

            case 3: {

                pengajuanCuti();
                break;
            }

            case 4: {

                selesaiCuti();
                break;
            }

            case 5: {

                prosesHapusKaryawan();
                break;
            }

           
            case 6: {

                undoAksi();
                break;
            }

           
            case 7: {

                tampilAntrian();
                break;
            }

            
            case 0: {

                cout << "program selesai" << endl;
                break;
            }

            
            default: {

                cout << "pilihan tidak valid" << endl;
            }
        }

    } while (pilihan != 0);

    return 0;
}
