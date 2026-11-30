// Africa Nurhanrafif 103012400150
#ifndef PEMBAYARAN_H
#define PEMBAYARAN_H

#include <string>
using namespace std;
#include "reservasi.h"

#define BAYAR_BERHASIL "Berhasil"
 #define BAYAR_GAGAL    "Gagal"

typedef struct NodePembayaran *addressPembayaran;

struct Pembayaran {
    int idPembayaran;
    int idReservasi;
    string tanggalPembayaran;
    string metodePembayaran;
    double totalPembayaran;
    string statusPembayaran;
};

struct NodePembayaran {
    Pembayaran info;
    addressPembayaran left;
    addressPembayaran right;
};

void buatBSTPembayaran(addressPembayaran &root);
addressPembayaran cariPembayaran(addressPembayaran root, int idPembayaran);

bool insertPembayaran(addressPembayaran &root, Pembayaran data);

void tampilPembayaranInOrder(addressPembayaran root);

int generateIdPembayaran(addressPembayaran root);

addressPembayaran cariPembayaranByReservasi(addressPembayaran root, int idReservasi);

bool prosesPembayaran(ListPelanggan LP, addressPembayaran &root, int idReservasi,
                      string metode, string tanggalBayar);

double hitungPengeluaranPelanggan(addressPelanggan pelanggan, addressPembayaran root);
addressPelanggan pelangganPengeluaranTertinggi(ListPelanggan LP, addressPembayaran root);
double hitungPendapatanBerhasil(addressPembayaran root);

#endif
