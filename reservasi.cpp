// Africa Nurhanrafif 103012400150
#include <iostream>
#include "reservasi.h"
using namespace std;

addressRelasi cariReservasi(ListPelanggan LP, int idReservasi, addressPelanggan &pemilik) {
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        addressRelasi r = pl->firstRelasi;
        while (r != NULL) {
            if (r->info.idReservasi == idReservasi) {
                pemilik = pl;
                return r;
            }
            r = r->next;
        }
        pl = pl->next;
    }
    pemilik = NULL;
    return NULL;
}

bool tambahReservasi(ListPelanggan LP, addressPelanggan pelanggan,
                     addressLapangan lapangan, Reservasi data) {
    if (pelanggan == NULL || lapangan == NULL) return false;

    if (data.jamMulai < 0 || data.jamMulai > 23) return false;
    if (data.durasiJam < 1 || data.jamMulai + data.durasiJam > 24) return false;

    addressPelanggan pemilik;
    if (cariReservasi(LP, data.idReservasi, pemilik) != NULL) return false;
    if (jadwalBentrok(LP, lapangan->info.kodeLapangan, data.tanggalReservasi,
                      data.jamMulai, data.durasiJam)) return false;

    addressRelasi r = new NodeRelasi;
    r->info = data;
    r->info.statusReservasi = RESERVASI_MENUNGGU;
    r->lapangan = lapangan;
    r->next = NULL;

    if (pelanggan->firstRelasi == NULL) {
        pelanggan->firstRelasi = r;
    } else {
        addressRelasi q = pelanggan->firstRelasi;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
    return true;
}

bool ubahStatusReservasi(ListPelanggan LP, int idReservasi, string statusBaru) {
    addressPelanggan pemilik;
    addressRelasi r = cariReservasi(LP, idReservasi, pemilik);
    if (r == NULL) return false;
    r->info.statusReservasi = statusBaru;
    return true;
}

bool hapusReservasi(ListPelanggan LP, int idReservasi) {
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        addressRelasi prev = NULL;
        addressRelasi r = pl->firstRelasi;
        while (r != NULL) {
            if (r->info.idReservasi == idReservasi) {
                if (prev == NULL) pl->firstRelasi = r->next;
                else prev->next = r->next;
                delete r;
                return true;
            }
            prev = r;
            r = r->next;
        }
        pl = pl->next;
    }
    return false;
}

void tampilReservasiPelanggan(addressPelanggan pelanggan) {
    if (pelanggan == NULL) return;
    addressRelasi r = pelanggan->firstRelasi;
    if (r == NULL) {
        cout << "  (belum ada reservasi)\n";
        return;
    }
    while (r != NULL) {
        cout << "  ID: " << r->info.idReservasi
             << " | Lapangan: " << r->lapangan->info.namaLapangan
             << " (" << r->lapangan->info.kodeLapangan << ")"
             << " | Tanggal: " << r->info.tanggalReservasi
             << " | Mulai: " << r->info.jamMulai << ":00"
             << " | Durasi: " << r->info.durasiJam << " jam"
             << " | Status: " << r->info.statusReservasi << '\n';
        r = r->next;
    }
}

void tampilSemuaReservasi(ListPelanggan LP) {
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        cout << pl->info.idPelanggan << " - " << pl->info.nama << '\n';
        tampilReservasiPelanggan(pl);
        pl = pl->next;
    }
}

double hitungTotalReservasi(addressRelasi r) {
    if (r == NULL || r->lapangan == NULL) return 0;
    return r->lapangan->info.hargaPerJam * r->info.durasiJam;
}

bool lapanganDipakai(ListPelanggan LP, string kodeLapangan) {
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        addressRelasi r = pl->firstRelasi;
        while (r != NULL) {
            if ((r->lapangan->info.kodeLapangan == kodeLapangan)) return true;
            r = r->next;
        }
        pl = pl->next;
    }
    return false;
}

bool jadwalBentrok(ListPelanggan LP, string kodeLapangan,
                   string tanggal, int jamMulai, int durasiJam) {
    int selesaiBaru = jamMulai + durasiJam;
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        addressRelasi r = pl->firstRelasi;
        while (r != NULL) {
            if ((r->lapangan->info.kodeLapangan == kodeLapangan) &&
                (r->info.tanggalReservasi == tanggal) &&
                (r->info.statusReservasi != RESERVASI_DIBATALKAN)) {
                int mulaiAda = r->info.jamMulai;
                int selesaiAda = r->info.jamMulai + r->info.durasiJam;
                if (jamMulai < selesaiAda && mulaiAda < selesaiBaru) return true;
            }
            r = r->next;
        }
        pl = pl->next;
    }
    return false;
}

int hitungReservasiLapangan(ListPelanggan LP, string kodeLapangan) {
    int jumlah = 0;
    addressPelanggan pl = LP.first;
    while (pl != NULL) {
        addressRelasi r = pl->firstRelasi;
        while (r != NULL) {
            if ((r->lapangan->info.kodeLapangan == kodeLapangan) &&
                (r->info.statusReservasi != RESERVASI_DIBATALKAN)) {
                jumlah++;
            }
            r = r->next;
        }
        pl = pl->next;
    }
    return jumlah;
}

addressLapangan lapanganReservasiTerbanyak(ListPelanggan LP, ListLapangan LL) {
    addressLapangan terbaik = NULL;
    int maks = 0;
    addressLapangan p = LL.first;
    while (p != NULL) {
        int jumlah = hitungReservasiLapangan(LP, p->info.kodeLapangan);
        if (jumlah > maks) {
            maks = jumlah;
            terbaik = p;
        }
        p = p->next;
    }
    return terbaik;
}

void tampilJadwalTersedia(ListPelanggan LP, addressLapangan lapangan,
                          string tanggal, int jamBuka, int jamTutup) {
    if (lapangan == NULL) return;
    cout << "Jadwal tersedia " << lapangan->info.namaLapangan
         << " pada " << tanggal << ":\n";

    bool ada = false;
    int mulai = -1;
    for (int jam = jamBuka; jam <= jamTutup; jam++) {
        bool kosong = (jam < jamTutup) &&
                      !jadwalBentrok(LP, lapangan->info.kodeLapangan, tanggal, jam, 1);
        if (kosong && mulai == -1) {
            mulai = jam;
        } else if (!kosong && mulai != -1) {
            cout << "  " << mulai << ":00 - " << jam << ":00\n";
            ada = true;
            mulai = -1;
        }
    }
    if (!ada) cout << "  (tidak ada jadwal kosong)\n";
}

void tampilRiwayatPelanggan(addressPelanggan pelanggan,
                            string tanggalAwal, string tanggalAkhir) {
    if (pelanggan == NULL) return;
    bool ada = false;
    addressRelasi r = pelanggan->firstRelasi;
    while (r != NULL) {
        if (r->info.tanggalReservasi >= tanggalAwal &&
            r->info.tanggalReservasi <= tanggalAkhir) {
            cout << "  ID: " << r->info.idReservasi
                 << " | Lapangan: " << r->lapangan->info.namaLapangan
                 << " | Tanggal: " << r->info.tanggalReservasi
                 << " | Mulai: " << r->info.jamMulai << ":00"
                 << " | Durasi: " << r->info.durasiJam << " jam"
                 << " | Status: " << r->info.statusReservasi << '\n';
            ada = true;
        }
        r = r->next;
    }
    if (!ada) cout << "  (tidak ada reservasi pada periode ini)\n";
}
