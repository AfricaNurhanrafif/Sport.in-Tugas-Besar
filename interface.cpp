// Africa Nurhanrafif 103012400150
#include <iostream>
#include <limits>
#include "interface.h"
#include "pelanggan.h"
#include "lapangan.h"
#include "reservasi.h"
#include "pembayaran.h"

using namespace std;

void tampilkanMenu() {
    cout << "\n========== SPORT.IN ==========\n";
    cout << "1. Kelola data pelanggan\n";
    cout << "2. Kelola data lapangan\n";
    cout << "3. Kelola reservasi\n";
    cout << "4. Proses pembayaran\n";
    cout << "5. Laporan pelanggan dengan pengeluaran tertinggi\n";
    cout << "6. Laporan total pendapatan aplikasi\n";
    cout << "7. Bonus: lapangan dengan reservasi terbanyak\n";
    cout << "8. Bonus: jadwal lapangan tersedia\n";
    cout << "9. Bonus: riwayat reservasi pelanggan\n";
    cout << "0. Keluar\n";
    cout << "Pilihan: ";
}

void muatDataDummy(ListPelanggan &LP, ListLapangan &LL,
                   addressPembayaran &rootPembayaran) {
    Pelanggan p;
    p.idPelanggan = 1001;
    p.nama = "Andi Saputra";
    p.nomorTelepon = "081234567801";
    p.email = "andi@email.test";
    tambahPelanggan(LP, p);

    p.idPelanggan = 1002;
    p.nama = "Budi Santoso";
    p.nomorTelepon = "081234567802";
    p.email = "budi@email.test";
    tambahPelanggan(LP, p);

    p.idPelanggan = 1003;
    p.nama = "Citra Lestari";
    p.nomorTelepon = "081234567803";
    p.email = "citra@email.test";
    tambahPelanggan(LP, p);

    Lapangan l;
    l.kodeLapangan = "LPG001";
    l.namaLapangan = "Futsal A";
    l.jenisOlahraga = "Futsal";
    l.hargaPerJam = 150000;
    tambahLapangan(LL, l);

    l.kodeLapangan = "LPG002";
    l.namaLapangan = "Badminton A";
    l.jenisOlahraga = "Badminton";
    l.hargaPerJam = 50000;
    tambahLapangan(LL, l);

    l.kodeLapangan = "LPG003";
    l.namaLapangan = "Basket A";
    l.jenisOlahraga = "Basket";
    l.hargaPerJam = 100000;
    tambahLapangan(LL, l);

    l.kodeLapangan = "LPG004";
    l.namaLapangan = "Voli A";
    l.jenisOlahraga = "Voli";
    l.hargaPerJam = 75000;
    tambahLapangan(LL, l);

    Reservasi r;
    r.idReservasi = 5001;
    r.tanggalReservasi = "2026-12-01";
    r.jamMulai = 9;
    r.durasiJam = 2;
    r.statusReservasi = RESERVASI_MENUNGGU;
    tambahReservasi(LP, cariPelanggan(LP, 1001), cariLapangan(LL, "LPG001"), r);

    r.idReservasi = 5002;
    r.tanggalReservasi = "2026-12-01";
    r.jamMulai = 10;
    r.durasiJam = 2;
    tambahReservasi(LP, cariPelanggan(LP, 1002), cariLapangan(LL, "LPG002"), r);

    r.idReservasi = 5003;
    r.tanggalReservasi = "2026-12-02";
    r.jamMulai = 13;
    r.durasiJam = 1;
    tambahReservasi(LP, cariPelanggan(LP, 1003), cariLapangan(LL, "LPG003"), r);

    r.idReservasi = 5004;
    r.tanggalReservasi = "2026-12-08";
    r.jamMulai = 12;
    r.durasiJam = 2;
    tambahReservasi(LP, cariPelanggan(LP, 1001), cariLapangan(LL, "LPG001"), r);

    r.idReservasi = 5005;
    r.tanggalReservasi = "2026-12-08";
    r.jamMulai = 14;
    r.durasiJam = 1;
    tambahReservasi(LP, cariPelanggan(LP, 1002), cariLapangan(LL, "LPG001"), r);

    prosesPembayaran(LP, rootPembayaran, 5001, "Transfer", "2026-12-01");
    prosesPembayaran(LP, rootPembayaran, 5002, "QRIS", "2026-12-01");
    prosesPembayaran(LP, rootPembayaran, 5003, "Tunai", "2026-12-02");
    prosesPembayaran(LP, rootPembayaran, 5004, "Transfer", "2026-12-08");
}

void jalankanMenu() {
    ListPelanggan LP;
    ListLapangan LL;
    addressPembayaran rootPembayaran;
    buatListPelanggan(LP);
    buatListLapangan(LL);
    buatBSTPembayaran(rootPembayaran);
    muatDataDummy(LP, LL, rootPembayaran);

    int pilihan;
    do {
        tampilkanMenu();
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilihan = -1;
        }

        switch (pilihan) {
            case 1:
                cout << "Modul pelanggan: operasi tambah/tampil/ubah/hapus.\n";
                break;
            case 2:
                cout << "Modul lapangan: operasi tambah/tampil/ubah/hapus.\n";
                break;
            case 3:
                cout << "Modul reservasi: pembuatan dan pengelolaan reservasi.\n";
                break;
            case 4:
                cout << "Modul pembayaran: pilih reservasi, catat pembayaran ke BST, lalu ubah status.\n";
                break;
            case 5: {
                addressPelanggan p = pelangganPengeluaranTertinggi(LP, rootPembayaran);
                if (p == NULL) {
                    cout << "Belum ada data pelanggan atau pembayaran berhasil.\n";
                } else {
                    cout << "Pelanggan dengan pengeluaran tertinggi:\n";
                    cout << p->info.idPelanggan << " | " << p->info.nama
                         << " | Total pengeluaran: Rp"
                         << hitungPengeluaranPelanggan(p, rootPembayaran) << '\n';
                }
                break;
            }
            case 6: {
                cout << "Total pendapatan dari pembayaran berhasil: Rp"
                     << hitungPendapatanBerhasil(rootPembayaran) << '\n';
                break;
            }
            case 7: {
                addressLapangan p = lapanganReservasiTerbanyak(LP, LL);
                if (p == NULL) {
                    cout << "Belum ada data lapangan atau reservasi.\n";
                } else {
                    cout << "Lapangan dengan reservasi terbanyak: "
                         << p->info.kodeLapangan << " | " << p->info.namaLapangan
                         << " | Jumlah reservasi: "
                         << hitungReservasiLapangan(LP, p->info.kodeLapangan) << '\n';
                }
                break;
            }
            case 8: {
                string kodeLapangan, tanggal;
                int jamBuka, jamTutup;
                cout << "Masukkan kode lapangan: ";
                cin >> kodeLapangan;
                cout << "Masukkan tanggal (YYYY-MM-DD): ";
                cin >> tanggal;
                cout << "Masukkan jam buka (0-23): ";
                cin >> jamBuka;
                cout << "Masukkan jam tutup (1-24): ";
                cin >> jamTutup;

                addressLapangan p = cariLapangan(LL, kodeLapangan);
                if (p == NULL) {
                    cout << "Lapangan tidak ditemukan.\n";
                } else if (jamBuka < 0 || jamBuka >= jamTutup || jamTutup > 24) {
                    cout << "Rentang jam tidak valid.\n";
                } else {
                    tampilJadwalTersedia(LP, p, tanggal, jamBuka, jamTutup);
                }
                break;
            }
            case 9: {
                int idPelanggan;
                string tanggalAwal, tanggalAkhir;
                cout << "Masukkan ID pelanggan: ";
                cin >> idPelanggan;
                cout << "Masukkan tanggal awal (YYYY-MM-DD): ";
                cin >> tanggalAwal;
                cout << "Masukkan tanggal akhir (YYYY-MM-DD): ";
                cin >> tanggalAkhir;

                addressPelanggan p = cariPelanggan(LP, idPelanggan);
                if (p == NULL) {
                    cout << "Pelanggan tidak ditemukan.\n";
                } else if (tanggalAwal > tanggalAkhir) {
                    cout << "Tanggal awal tidak boleh melewati tanggal akhir.\n";
                } else {
                    cout << "Riwayat reservasi " << p->info.nama << ":\n";
                    tampilRiwayatPelanggan(p, tanggalAwal, tanggalAkhir);
                }
                break;
            }
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
