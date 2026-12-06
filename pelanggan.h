// Africa Nurhanrafif 103012400150
#ifndef LAPANGAN_H
#define LAPANGAN_H

#include <string>
using namespace std;

typedef struct NodeLapangan *addressLapangan;

struct Lapangan {
    string kodeLapangan;
    string namaLapangan;
    string jenisOlahraga;
    double hargaPerJam;
};

struct NodeLapangan {
    Lapangan info;
    addressLapangan next;
};

struct ListLapangan {
    addressLapangan first;
};

void buatListLapangan(ListLapangan &L);
addressLapangan cariLapangan(ListLapangan L, string kodeLapangan);

bool tambahLapangan(ListLapangan &L, Lapangan data);

bool ubahLapangan(ListLapangan &L, string kodeLapangan, Lapangan dataBaru);

bool hapusLapangan(ListLapangan &L, string kodeLapangan);

void tampilLapangan(ListLapangan L);

#endif
