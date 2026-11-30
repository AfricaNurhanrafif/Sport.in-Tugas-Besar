// Africa Nurhanrafif 103012400150
#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>
using namespace std;

typedef struct NodeRelasi *addressRelasi;
typedef struct NodePelanggan *addressPelanggan;

struct Pelanggan {
    int idPelanggan;
    string nama;
    string nomorTelepon;
    string email;
};

struct NodePelanggan {
    Pelanggan info;
    addressRelasi firstRelasi;
    addressPelanggan next;
};

struct ListPelanggan {
    addressPelanggan first;
};

void buatListPelanggan(ListPelanggan &L);
addressPelanggan cariPelanggan(ListPelanggan L, int idPelanggan);

bool tambahPelanggan(ListPelanggan &L, Pelanggan data);

bool ubahPelanggan(ListPelanggan &L, int idPelanggan, Pelanggan dataBaru);

bool hapusPelanggan(ListPelanggan &L, int idPelanggan);

void tampilPelanggan(ListPelanggan L);

#endif
