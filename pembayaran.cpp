// Africa Nurhanrafif 103012400150
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include "pembayaran.h"
using namespace std;

void buatBSTPembayaran(addressPembayaran &root) {
    root = NULL;
}

addressPembayaran cariPembayaran(addressPembayaran root, int idPembayaran) {
    if (root == NULL || root->info.idPembayaran == idPembayaran) return root;
    if (idPembayaran < root->info.idPembayaran)
        return cariPembayaran(root->left, idPembayaran);
    return cariPembayaran(root->right, idPembayaran);
}

bool insertPembayaran(addressPembayaran &root, Pembayaran data) {
    if (root == NULL) {
        root = new NodePembayaran;
        root->info = data;
        root->left = NULL;
        root->right = NULL;
        return true;
    }
    if (data.idPembayaran < root->info.idPembayaran)
        return insertPembayaran(root->left, data);
    if (data.idPembayaran > root->info.idPembayaran)
        return insertPembayaran(root->right, data);
    return false;
}

void tampilPembayaranInOrder(addressPembayaran root) {
    if (root != NULL) {
        tampilPembayaranInOrder(root->left);
        cout << "ID Pembayaran: " << root->info.idPembayaran
             << " | ID Reservasi: " << root->info.idReservasi
             << " | Tanggal: " << root->info.tanggalPembayaran
             << " | Metode: " << root->info.metodePembayaran
             << " | Total: Rp" << root->info.totalPembayaran
             << " | Status: " << root->info.statusPembayaran << '\n';
        tampilPembayaranInOrder(root->right);
    }
}

int generateIdPembayaran(addressPembayaran root) {
    static bool sudahSeed = false;
    if (!sudahSeed) {
        srand((unsigned) time(NULL));
        sudahSeed = true;
    }
    int id;
    do {
        id = 100000 + ((rand() % 1000) * 1000 + (rand() % 1000)) % 900000;
    } while (cariPembayaran(root, id) != NULL);
    return id;
}

addressPembayaran cariPembayaranByReservasi(addressPembayaran root, int idReservasi) {
    if (root == NULL) return NULL;
    if (root->info.idReservasi == idReservasi) return root;
    addressPembayaran hasil = cariPembayaranByReservasi(root->left, idReservasi);
    if (hasil != NULL) return hasil;
    return cariPembayaranByReservasi(root->right, idReservasi);
}

bool prosesPembayaran(ListPelanggan LP, addressPembayaran &root, int idReservasi,
                      string metode, string tanggalBayar) {
    addressPelanggan pemilik;
    addressRelasi r = cariReservasi(LP, idReservasi, pemilik);
    if (r == NULL) return false;

    if ((r->info.statusReservasi != RESERVASI_MENUNGGU)) return false;
    if (cariPembayaranByReservasi(root, idReservasi) != NULL) return false;

    Pembayaran b;
    b.idPembayaran = generateIdPembayaran(root);
    b.idReservasi = idReservasi;
    b.tanggalPembayaran = tanggalBayar;
    b.metodePembayaran = metode;
    b.totalPembayaran = hitungTotalReservasi(r);
    b.statusPembayaran = BAYAR_BERHASIL;

    if (!insertPembayaran(root, b)) return false;

    r->info.statusReservasi = RESERVASI_DIBAYAR;
    return true;
}

double hitungPengeluaranPelanggan(addressPelanggan pelanggan, addressPembayaran root) {
    if (pelanggan == NULL) return 0;
    double total = 0;
    addressRelasi r = pelanggan->firstRelasi;
    while (r != NULL) {
        addressPembayaran b = cariPembayaranByReservasi(root, r->info.idReservasi);
        if (b != NULL && (b->info.statusPembayaran == BAYAR_BERHASIL))
            total += b->info.totalPembayaran;
        r = r->next;
    }
    return total;
}

addressPelanggan pelangganPengeluaranTertinggi(ListPelanggan LP, addressPembayaran root) {
    addressPelanggan terbaik = NULL;
    double maks = 0;
    addressPelanggan p = LP.first;
    while (p != NULL) {
        double total = hitungPengeluaranPelanggan(p, root);
        if (total > maks) {
            maks = total;
            terbaik = p;
        }
        p = p->next;
    }
    return terbaik;
}

double hitungPendapatanBerhasil(addressPembayaran root) {
    if (root == NULL) return 0;
    double total = 0;
    if ((root->info.statusPembayaran == BAYAR_BERHASIL))
        total = root->info.totalPembayaran;
    return total + hitungPendapatanBerhasil(root->left)
                 + hitungPendapatanBerhasil(root->right);
}
