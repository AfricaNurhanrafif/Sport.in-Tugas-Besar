// Africa Nurhanrafif 103012400150
#include <iostream>
#include "pelanggan.h"
#include "reservasi.h"
using namespace std;

void buatListPelanggan(ListPelanggan &L) { L.first = NULL; }

addressPelanggan buatElemenPelanggan(Pelanggan data) {
    addressPelanggan p = new NodePelanggan;
    p->info = data;
    p->next = NULL;
    p->firstRelasi = NULL;
    return p;
}

void insertFirstPelanggan(ListPelanggan &L, addressPelanggan p) {
    if (p == NULL) return;
    p->next = L.first;
    L.first = p;
}

void insertLastPelanggan(ListPelanggan &L, addressPelanggan p) {
    if (p == NULL) return;
    p->next = NULL;
    if (L.first == NULL) L.first = p;
    else {
        addressPelanggan q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

bool insertAfterPelanggan(ListPelanggan &L, int idSebelum, addressPelanggan p) {
    addressPelanggan q = cariPelanggan(L, idSebelum);
    if (q == NULL || p == NULL) return false;
    p->next = q->next;
    q->next = p;
    return true;
}

addressPelanggan deleteFirstPelanggan(ListPelanggan &L) {
    if (L.first == NULL) return NULL;
    addressPelanggan p = L.first;
    L.first = p->next;
    p->next = NULL;
    return p;
}

addressPelanggan deleteLastPelanggan(ListPelanggan &L) {
    if (L.first == NULL) return NULL;
    if (L.first->next == NULL) return deleteFirstPelanggan(L);
    addressPelanggan q = L.first;
    while (q->next->next != NULL) q = q->next;
    addressPelanggan p = q->next;
    q->next = NULL;
    return p;
}

addressPelanggan deleteAfterPelanggan(ListPelanggan &L, int idSebelum) {
    addressPelanggan q = cariPelanggan(L, idSebelum);
    if (q == NULL || q->next == NULL) return NULL;
    addressPelanggan p = q->next;
    q->next = p->next;
    p->next = NULL;
    return p;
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
    insertLastPelanggan(L, buatElemenPelanggan(data));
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
    while (p != NULL && p->info.idPelanggan != idPelanggan) {
        prev = p; p = p->next;
    }
    if (p == NULL) return false;
    addressRelasi r = p->firstRelasi;
    while (r != NULL) {
        addressRelasi hapus = r; r = r->next; delete hapus;
    }
    if (prev == NULL) L.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

void tampilPelanggan(ListPelanggan L) {
    addressPelanggan p = L.first;
    if (p == NULL) { cout << "(belum ada data pelanggan)\\n"; return; }
    while (p != NULL) {
        cout << p->info.idPelanggan << " | " << p->info.nama << " | "
             << p->info.nomorTelepon << " | " << p->info.email << '\n';
        p = p->next;
    }
}
