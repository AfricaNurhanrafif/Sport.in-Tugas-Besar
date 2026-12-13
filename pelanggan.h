// Africa Nurhanrafif 103012400150
#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>
using namespace std;

typedef struct NodePelanggan *addressPelanggan;
typedef struct NodeRelasi *addressRelasi;

struct Pelanggan {
    int idPelanggan;
    string nama;
    string nomorTelepon;
    string email;
};

struct NodePelanggan {
    Pelanggan info;
    addressPelanggan next;
    addressRelasi firstRelasi;
};

struct ListPelanggan {
    addressPelanggan first;
};

void buatListPelanggan(ListPelanggan &L);
addressPelanggan buatElemenPelanggan(Pelanggan data);
void insertFirstPelanggan(ListPelanggan &L, addressPelanggan p);
void insertLastPelanggan(ListPelanggan &L, addressPelanggan p);
bool insertAfterPelanggan(ListPelanggan &L, int idSebelum, addressPelanggan p);
addressPelanggan deleteFirstPelanggan(ListPelanggan &L);
addressPelanggan deleteLastPelanggan(ListPelanggan &L);
addressPelanggan deleteAfterPelanggan(ListPelanggan &L, int idSebelum);

addressPelanggan cariPelanggan(ListPelanggan L, int idPelanggan);
bool tambahPelanggan(ListPelanggan &L, Pelanggan data);
bool ubahPelanggan(ListPelanggan &L, int idPelanggan, Pelanggan dataBaru);
bool hapusPelanggan(ListPelanggan &L, int idPelanggan);
void tampilPelanggan(ListPelanggan L);

#endif
