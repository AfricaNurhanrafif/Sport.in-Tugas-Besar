// Africa Nurhanrafif 103012400150
#include <iostream>
#include "pelanggan.h"
#include "reservasi.h"   // NodeRelasi lengkapin dulu buat hapusPelanggan
using namespace std;

void buatListPelanggan(ListPelanggan &L) {
    L.first = NULL;
}

addressPelanggan cariPelanggan(ListPelanggan L, int idPelanggan) {
    addressPelanggan p = L.first;
    while (p != NULL) {
        if (p->info.idPelanggan == idPelanggan) return p;
        p = p->next;
    }
    return NULL;
}

bool tambahPelanggan(ListPelanggan &L, Pelanggan data) {
    if (cariPelanggan(L, data.idPelanggan) != NULL) return false;

    addressPelanggan p = new NodePelanggan;
    p->info = data;
    p->firstRelasi = NULL;   // ga punya reservasi
    p->next = NULL;

    if (L.first == NULL) {
        L.first = p;
    } else {
        addressPelanggan q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}

bool ubahPelanggan(ListPelanggan &L, int idPelanggan, Pelanggan dataBaru) {
    addressPelanggan p = cariPelanggan(L, idPelanggan);
    if (p == NULL) return false;

    p->info.nama = dataBaru.nama;
    p->info.nomorTelepon = dataBaru.nomorTelepon;
    p->info.email = dataBaru.email;
    return true;
}

bool hapusPelanggan(ListPelanggan &L, int idPelanggan) {
    addressPelanggan prev = NULL;
    addressPelanggan p = L.first;
    while (p != NULL) {
        if (p->info.idPelanggan == idPelanggan) {
            addressRelasi r = p->firstRelasi;
            while (r != NULL) {
                addressRelasi hapus = r;
                r = r->next;
                delete hapus;
            }
            if (prev == NULL) L.first = p->next;
            else prev->next = p->next;
            delete p;
            return true;
        }
        prev = p;
        p = p->next;
    }
    return false;
}

void tampilPelanggan(ListPelanggan L) {
    addressPelanggan p = L.first;
    while (p != NULL) {
        cout << p->info.idPelanggan << " | " << p->info.nama
             << " | " << p->info.nomorTelepon << " | " << p->info.email << '\n';
        p = p->next;
    }
}
