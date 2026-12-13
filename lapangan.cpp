// Africa Nurhanrafif 103012400150
#include <iostream>
#include "lapangan.h"
using namespace std;

void buatListLapangan(ListLapangan &L) {
    L.first = NULL;
}

addressLapangan buatElemenLapangan(Lapangan data) {
    addressLapangan p = new NodeLapangan;
    p->info = data;
    p->next = NULL;
    return p;
}

void insertFirstLapangan(ListLapangan &L, addressLapangan p) {
    if (p == NULL) return;
    p->next = L.first;
    L.first = p;
}

void insertLastLapangan(ListLapangan &L, addressLapangan p) {
    if (p == NULL) return;
    p->next = NULL;
    if (L.first == NULL) L.first = p;
    else {
        addressLapangan q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

addressLapangan cariLapangan(ListLapangan L, string kodeLapangan) {
    addressLapangan p = L.first;
    while (p != NULL) {
        if (p->info.kodeLapangan == kodeLapangan) return p;
        p = p->next;
    }
    return NULL;
}

bool insertAfterLapangan(ListLapangan &L, string kodeSebelum, addressLapangan p) {
    addressLapangan q = cariLapangan(L, kodeSebelum);
    if (q == NULL || p == NULL) return false;
    p->next = q->next;
    q->next = p;
    return true;
}

addressLapangan deleteFirstLapangan(ListLapangan &L) {
    if (L.first == NULL) return NULL;
    addressLapangan p = L.first;
    L.first = p->next;
    p->next = NULL;
    return p;
}

addressLapangan deleteLastLapangan(ListLapangan &L) {
    if (L.first == NULL) return NULL;
    if (L.first->next == NULL) return deleteFirstLapangan(L);
    addressLapangan q = L.first;
    while (q->next->next != NULL) q = q->next;
    addressLapangan p = q->next;
    q->next = NULL;
    return p;
}

addressLapangan deleteAfterLapangan(ListLapangan &L, string kodeSebelum) {
    addressLapangan q = cariLapangan(L, kodeSebelum);
    if (q == NULL || q->next == NULL) return NULL;
    addressLapangan p = q->next;
    q->next = p->next;
    p->next = NULL;
    return p;
}

bool tambahLapangan(ListLapangan &L, Lapangan data) {
    if (cariLapangan(L, data.kodeLapangan) != NULL) return false;
    insertLastLapangan(L, buatElemenLapangan(data));
    return true;
}

bool ubahLapangan(ListLapangan &L, string kodeLapangan, Lapangan dataBaru) {
    addressLapangan p = cariLapangan(L, kodeLapangan);
    if (p == NULL) return false;

    p->info.namaLapangan = dataBaru.namaLapangan;
    p->info.jenisOlahraga = dataBaru.jenisOlahraga;
    p->info.hargaPerJam = dataBaru.hargaPerJam;
    return true;
}

bool hapusLapangan(ListLapangan &L, string kodeLapangan) {
    addressLapangan prev = NULL;
    addressLapangan p = L.first;
    while (p != NULL) {
        if ((p->info.kodeLapangan == kodeLapangan)) {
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

void tampilLapangan(ListLapangan L) {
    addressLapangan p = L.first;
    while (p != NULL) {
        cout << p->info.kodeLapangan << " | " << p->info.namaLapangan
             << " | " << p->info.jenisOlahraga << " | Rp"
             << p->info.hargaPerJam << "/jam\n";
        p = p->next;
    }
}
