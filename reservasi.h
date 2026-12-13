// Africa Nurhanrafif 103012400150
#ifndef RESERVASI_H
#define RESERVASI_H

#include <string>
using namespace std;
#include "pelanggan.h"
#include "lapangan.h"

#define RESERVASI_MENUNGGU   "Menunggu"
#define RESERVASI_DIBAYAR    "Dibayar"
#define RESERVASI_DIBATALKAN "Dibatalkan"

typedef struct NodeRelasi *addressRelasi;

struct Reservasi {
    int idReservasi;
    string tanggalReservasi;
    int jamMulai;
    int durasiJam;
    string statusReservasi;
};

struct NodeRelasi {
    Reservasi info;
    addressLapangan lapangan;
    addressRelasi next;
};


addressRelasi buatElemenReservasi(Reservasi data, addressLapangan lapangan);
void insertFirstReservasi(addressPelanggan pelanggan, addressRelasi r);
void insertLastReservasi(addressPelanggan pelanggan, addressRelasi r);
bool insertAfterReservasi(addressPelanggan pelanggan, int idSebelum, addressRelasi r);
addressRelasi deleteFirstReservasi(addressPelanggan pelanggan);
addressRelasi deleteLastReservasi(addressPelanggan pelanggan);
addressRelasi deleteAfterReservasi(addressPelanggan pelanggan, int idSebelum);
addressRelasi cariReservasiPadaPelanggan(addressPelanggan pelanggan, int idReservasi);

bool tambahReservasi(ListPelanggan LP, addressPelanggan pelanggan,
                     addressLapangan lapangan, Reservasi data);

addressRelasi cariReservasi(ListPelanggan LP, int idReservasi, addressPelanggan &pemilik);

bool ubahStatusReservasi(ListPelanggan LP, int idReservasi, string statusBaru);
bool hapusReservasi(ListPelanggan LP, int idReservasi);

void tampilReservasiPelanggan(addressPelanggan pelanggan);
void tampilSemuaReservasi(ListPelanggan LP);

double hitungTotalReservasi(addressRelasi r);
bool lapanganDipakai(ListPelanggan LP, string kodeLapangan);
bool jadwalBentrok(ListPelanggan LP, string kodeLapangan,
                   string tanggal, int jamMulai, int durasiJam);

int hitungReservasiLapangan(ListPelanggan LP, string kodeLapangan);
addressLapangan lapanganReservasiTerbanyak(ListPelanggan LP, ListLapangan LL);
void tampilJadwalTersedia(ListPelanggan LP, addressLapangan lapangan,
                          string tanggal, int jamBuka, int jamTutup);
void tampilRiwayatPelanggan(addressPelanggan pelanggan,
                            string tanggalAwal, string tanggalAkhir);

#endif
