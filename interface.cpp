// Africa Nurhanrafif 103012400150
#include <iostream>
#include <limits>
#include "interface.h"
#include "pelanggan.h"
#include "lapangan.h"
#include "reservasi.h"
#include "pembayaran.h"
using namespace std;

void bersihkanBaris() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void inputTeks(string pesan, string &hasil) {
    cout << pesan;
    getline(cin, hasil);
}

void muatDataDummy(ListPelanggan &LP, ListLapangan &LL, addressPembayaran &root) {
    Pelanggan p;
    p.idPelanggan=1001; p.nama="Andi Saputra"; p.nomorTelepon="081234567801"; p.email="andi@email.test"; tambahPelanggan(LP,p);
    p.idPelanggan=1002; p.nama="Budi Santoso"; p.nomorTelepon="081234567802"; p.email="budi@email.test"; tambahPelanggan(LP,p);
    p.idPelanggan=1003; p.nama="Citra Lestari"; p.nomorTelepon="081234567803"; p.email="citra@email.test"; tambahPelanggan(LP,p);

    Lapangan l;
    l.kodeLapangan="LPG001"; l.namaLapangan="Futsal A"; l.jenisOlahraga="Futsal"; l.hargaPerJam=150000; tambahLapangan(LL,l);
    l.kodeLapangan="LPG002"; l.namaLapangan="Badminton A"; l.jenisOlahraga="Badminton"; l.hargaPerJam=50000; tambahLapangan(LL,l);
    l.kodeLapangan="LPG003"; l.namaLapangan="Basket A"; l.jenisOlahraga="Basket"; l.hargaPerJam=100000; tambahLapangan(LL,l);
    l.kodeLapangan="LPG004"; l.namaLapangan="Voli A"; l.jenisOlahraga="Voli"; l.hargaPerJam=75000; tambahLapangan(LL,l);

    Reservasi r;
    r.idReservasi=5001; r.tanggalReservasi="2026-12-01"; r.jamMulai=9; r.durasiJam=2; r.statusReservasi=RESERVASI_MENUNGGU;
    tambahReservasi(LP,cariPelanggan(LP,1001),cariLapangan(LL,"LPG001"),r);
    r.idReservasi=5002; r.tanggalReservasi="2026-12-01"; r.jamMulai=10; r.durasiJam=2;
    tambahReservasi(LP,cariPelanggan(LP,1002),cariLapangan(LL,"LPG002"),r);
    r.idReservasi=5003; r.tanggalReservasi="2026-12-02"; r.jamMulai=13; r.durasiJam=1;
    tambahReservasi(LP,cariPelanggan(LP,1003),cariLapangan(LL,"LPG003"),r);
    r.idReservasi=5004; r.tanggalReservasi="2026-12-08"; r.jamMulai=12; r.durasiJam=2;
    tambahReservasi(LP,cariPelanggan(LP,1001),cariLapangan(LL,"LPG001"),r);
    r.idReservasi=5005; r.tanggalReservasi="2026-12-08"; r.jamMulai=14; r.durasiJam=1;
    tambahReservasi(LP,cariPelanggan(LP,1002),cariLapangan(LL,"LPG001"),r);

    prosesPembayaran(LP,root,5001,"Transfer","2026-12-01");
    prosesPembayaran(LP,root,5002,"QRIS","2026-12-01");
    prosesPembayaran(LP,root,5003,"Tunai","2026-12-02");
    prosesPembayaran(LP,root,5004,"Transfer","2026-12-08");
}

void menuPelanggan(ListPelanggan &LP) {
    int pilih;
    do {
        cout << "\n--- KELOLA PELANGGAN ---\n1. Tampilkan semua\n2. Cari\n3. Tambah\n4. Ubah\n5. Hapus\n0. Kembali\nPilihan: ";
        if (!(cin >> pilih)) { cin.clear(); bersihkanBaris(); pilih=-1; continue; }
        if (pilih==1) tampilPelanggan(LP);
        else if (pilih==2) {
            int id; cout<<"ID pelanggan: "; cin>>id;
            addressPelanggan p=cariPelanggan(LP,id);
            if(p==NULL) cout<<"Pelanggan tidak ditemukan.\n";
            else cout<<p->info.idPelanggan<<" | "<<p->info.nama<<" | "<<p->info.nomorTelepon<<" | "<<p->info.email<<"\n";
        } else if (pilih==3) {
            Pelanggan p; cout<<"ID: ";cin>>p.idPelanggan; bersihkanBaris();
            inputTeks("Nama: ",p.nama); inputTeks("Nomor telepon: ",p.nomorTelepon); inputTeks("Email: ",p.email);
            cout<<(tambahPelanggan(LP,p)?"Pelanggan berhasil ditambahkan.\n":"Gagal: ID sudah digunakan.\n");
        } else if (pilih==4) {
            Pelanggan p; cout<<"ID pelanggan yang diubah: ";cin>>p.idPelanggan; bersihkanBaris();
            inputTeks("Nama baru: ",p.nama); inputTeks("Nomor telepon baru: ",p.nomorTelepon); inputTeks("Email baru: ",p.email);
            cout<<(ubahPelanggan(LP,p.idPelanggan,p)?"Data berhasil diubah.\n":"Pelanggan tidak ditemukan.\n");
        } else if (pilih==5) {
            int id; cout<<"ID pelanggan yang dihapus: ";cin>>id;
            cout<<(hapusPelanggan(LP,id)?"Pelanggan dihapus beserta reservasinya.\n":"Pelanggan tidak ditemukan.\n");
        } else if(pilih!=0) cout<<"Pilihan tidak valid.\n";
    } while(pilih!=0);
}

void menuLapangan(ListLapangan &LL, ListPelanggan LP) {
    int pilih;
    do {
        cout << "\n--- KELOLA LAPANGAN ---\n1. Tampilkan semua\n2. Cari\n3. Tambah\n4. Ubah\n5. Hapus\n0. Kembali\nPilihan: ";
        if (!(cin >> pilih)) { cin.clear(); bersihkanBaris(); pilih=-1; continue; }
        if(pilih==1) tampilLapangan(LL);
        else if(pilih==2) {
            string kode; cout<<"Kode lapangan: ";cin>>kode;
            addressLapangan p=cariLapangan(LL,kode);
            if(p==NULL) cout<<"Lapangan tidak ditemukan.\n";
            else cout<<p->info.kodeLapangan<<" | "<<p->info.namaLapangan<<" | "<<p->info.jenisOlahraga<<" | Rp"<<p->info.hargaPerJam<<"/jam\n";
        } else if(pilih==3) {
            Lapangan l; cout<<"Kode: ";cin>>l.kodeLapangan; bersihkanBaris();
            inputTeks("Nama lapangan: ",l.namaLapangan); inputTeks("Jenis olahraga: ",l.jenisOlahraga);
            cout<<"Harga per jam: ";cin>>l.hargaPerJam;
            if(l.hargaPerJam<=0) cout<<"Harga harus lebih dari 0.\n";
            else cout<<(tambahLapangan(LL,l)?"Lapangan berhasil ditambahkan.\n":"Gagal: kode sudah digunakan.\n");
        } else if(pilih==4) {
            string kode; Lapangan l; cout<<"Kode lapangan: ";cin>>kode; bersihkanBaris();
            inputTeks("Nama baru: ",l.namaLapangan); inputTeks("Jenis olahraga baru: ",l.jenisOlahraga);
            cout<<"Harga per jam baru: ";cin>>l.hargaPerJam;
            if(l.hargaPerJam<=0) cout<<"Harga harus lebih dari 0.\n";
            else cout<<(ubahLapangan(LL,kode,l)?"Data berhasil diubah.\n":"Lapangan tidak ditemukan.\n");
        } else if(pilih==5) {
            string kode; cout<<"Kode lapangan yang dihapus: ";cin>>kode;
            if(lapanganDipakai(LP,kode)) cout<<"Tidak bisa menghapus: lapangan sudah memiliki reservasi.\n";
            else cout<<(hapusLapangan(LL,kode)?"Lapangan berhasil dihapus.\n":"Lapangan tidak ditemukan.\n");
        } else if(pilih!=0) cout<<"Pilihan tidak valid.\n";
    } while(pilih!=0);
}

void menuReservasi(ListPelanggan &LP, ListLapangan LL) {
    int pilih;
    do {
        cout<<"\n--- KELOLA RESERVASI ---\n1. Tampilkan semua\n2. Cari reservasi\n3. Tambah reservasi\n4. Batalkan reservasi\n0. Kembali\nPilihan: ";
        if(!(cin>>pilih)){cin.clear();bersihkanBaris();pilih=-1;continue;}
        if(pilih==1) tampilSemuaReservasi(LP);
        else if(pilih==2) {
            int id; addressPelanggan pemilik; cout<<"ID reservasi: ";cin>>id;
            addressRelasi r=cariReservasi(LP,id,pemilik);
            if(r==NULL) cout<<"Reservasi tidak ditemukan.\n";
            else { cout<<"Pelanggan: "<<pemilik->info.nama<<" | "; tampilReservasiPelanggan(pemilik); }
        } else if(pilih==3) {
            int idP,idR,jam,durasi; string kode,tanggal;
            cout<<"ID pelanggan: ";cin>>idP; cout<<"Kode lapangan: ";cin>>kode;
            cout<<"ID reservasi baru: ";cin>>idR; cout<<"Tanggal (YYYY-MM-DD): ";cin>>tanggal;
            cout<<"Jam mulai (0-23): ";cin>>jam; cout<<"Durasi jam: ";cin>>durasi;
            Reservasi r; r.idReservasi=idR; r.tanggalReservasi=tanggal; r.jamMulai=jam; r.durasiJam=durasi; r.statusReservasi=RESERVASI_MENUNGGU;
            cout<<(tambahReservasi(LP,cariPelanggan(LP,idP),cariLapangan(LL,kode),r)?"Reservasi berhasil dibuat.\n":"Gagal membuat reservasi. Periksa pelanggan, lapangan, ID, jam, durasi, dan bentrok jadwal.\n");
        } else if(pilih==4) {
            int id; cout<<"ID reservasi yang dibatalkan: ";cin>>id;
            addressPelanggan pemilik; addressRelasi r=cariReservasi(LP,id,pemilik);
            if(r==NULL) cout<<"Reservasi tidak ditemukan.\n";
            else if(r->info.statusReservasi==RESERVASI_DIBAYAR) cout<<"Reservasi sudah dibayar, tidak dapat dibatalkan melalui menu ini.\n";
            else { r->info.statusReservasi=RESERVASI_DIBATALKAN; cout<<"Reservasi berhasil dibatalkan.\n"; }
        } else if(pilih!=0) cout<<"Pilihan tidak valid.\n";
    } while(pilih!=0);
}

void jalankanMenu() {
    ListPelanggan LP; ListLapangan LL; addressPembayaran root;
    buatListPelanggan(LP); buatListLapangan(LL); buatBSTPembayaran(root);
    muatDataDummy(LP,LL,root);
    int pilih;
    do {
        cout<<"\n========== SPORT.IN ==========\n1. Kelola pelanggan\n2. Kelola lapangan\n3. Kelola reservasi\n4. Proses pembayaran\n5. Tampilkan pembayaran (BST)\n6. Laporan pengeluaran pelanggan tertinggi\n7. Laporan total pendapatan\n8. Lapangan dengan reservasi terbanyak\n9. Jadwal lapangan tersedia\n10. Riwayat reservasi pelanggan\n0. Keluar\nPilihan: ";
        if(!(cin>>pilih)){cin.clear();bersihkanBaris();cout<<"Input harus berupa angka.\n";continue;}
        if(pilih==1) menuPelanggan(LP);
        else if(pilih==2) menuLapangan(LL,LP);
        else if(pilih==3) menuReservasi(LP,LL);
        else if(pilih==4) {
            int id; string metode,tanggal;
            cout<<"ID reservasi yang dibayar: ";cin>>id;
            cout<<"Metode pembayaran (Transfer/QRIS/Tunai): ";cin>>metode;
            cout<<"Tanggal pembayaran (YYYY-MM-DD): ";cin>>tanggal;
            cout<<(prosesPembayaran(LP,root,id,metode,tanggal)?"Pembayaran berhasil disimpan ke BST.\n":"Pembayaran gagal. Pastikan reservasi ada, masih menunggu, dan belum dibayar.\n");
        } else if(pilih==5) tampilPembayaranInOrder(root);
        else if(pilih==6) {
            addressPelanggan p=pelangganPengeluaranTertinggi(LP,root);
            if(p==NULL) cout<<"Belum ada pembayaran berhasil.\n";
            else cout<<p->info.nama<<" (ID "<<p->info.idPelanggan<<") | Total: Rp"<<hitungPengeluaranPelanggan(p,root)<<"\n";
        } else if(pilih==7) cout<<"Total pendapatan pembayaran berhasil: Rp"<<hitungPendapatanBerhasil(root)<<"\n";
        else if(pilih==8) {
            addressLapangan p=lapanganReservasiTerbanyak(LP,LL);
            if(p==NULL) cout<<"Belum ada data lapangan atau reservasi.\n";
            else cout<<p->info.kodeLapangan<<" | "<<p->info.namaLapangan<<" | "<<hitungReservasiLapangan(LP,p->info.kodeLapangan)<<" reservasi aktif\n";
        } else if(pilih==9) {
            string kode,tanggal; int buka,tutup;
            cout<<"Kode lapangan: ";cin>>kode; cout<<"Tanggal (YYYY-MM-DD): ";cin>>tanggal;
            cout<<"Jam buka (0-23): ";cin>>buka; cout<<"Jam tutup (1-24): ";cin>>tutup;
            addressLapangan l=cariLapangan(LL,kode);
            if(l==NULL) cout<<"Lapangan tidak ditemukan.\n";
            else if(buka<0||buka>=tutup||tutup>24) cout<<"Rentang jam tidak valid.\n";
            else tampilJadwalTersedia(LP,l,tanggal,buka,tutup);
        } else if(pilih==10) {
            int id; string awal,akhir; cout<<"ID pelanggan: ";cin>>id;
            cout<<"Tanggal awal (YYYY-MM-DD): ";cin>>awal; cout<<"Tanggal akhir (YYYY-MM-DD): ";cin>>akhir;
            addressPelanggan p=cariPelanggan(LP,id);
            if(p==NULL) cout<<"Pelanggan tidak ditemukan.\n";
            else if(awal>akhir) cout<<"Tanggal awal tidak boleh melewati tanggal akhir.\n";
            else tampilRiwayatPelanggan(p,awal,akhir);
        } else if(pilih==0) cout<<"Program selesai.\n";
        else cout<<"Pilihan tidak valid.\n";
    } while(pilih!=0);
}
