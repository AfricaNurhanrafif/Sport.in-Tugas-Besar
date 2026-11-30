// Africa Nurhanrafif 103012400150
#include <iostream>
#include "lapangan.h"
using namespace std;

void buatListLapangan(ListLapangan &L) {
    L.first = NULL;
}

addressLapangan cariLapangan(ListLapangan L, string kodeLapangan) {
    addressLapangan p = L.first;
    while (p != NULL) {
        if ((p->info.kodeLapangan == kodeLapangan)) return p;
        p = p->next;
    }
    return NULL;
}

bool tambahLapangan(ListLapangan &L, Lapangan data) {
    if (cariLapangan(L, data.kodeLapangan) != NULL) return false;

    addressLapangan p = new NodeLapangan;
    p->info = data;
    p->next = NULL;

    if (L.first == NULL) {
        L.first = p;
    } else {
        addressLapangan q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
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
