#include <iostream>
#include <cstdlib>   // untuk system("cls") dan system("pause") -> Windows (cmd) only
#include "Func.h"
#include "Main.h"

using namespace std;

void tambahKosKeList(List_kos &L, adr_kos p){
    if (L.first == nullptr){
        L.first = p;
        L.last = p;
    }else{
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    L.jml++;
}

void tambahPenghuniKeList(List_penghuni &L, adr_penghuni p){
    if (L.first == nullptr){
        L.first = p;
        L.last = p;
    }else{
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    L.jml++;
}

void isiDataDummy(List_kos &LK, List_penghuni &LP){
    Kos k1;
    k1.nama = "Wisma_Ceria";
    k1.lokasi = "Sukabirus";
    k1.kategori = "Putra";
    k1.kontak = "085721094832";
    k1.jml_kamar = 0;
    k1.sarana = {true, true, true, true, false, true, true};
    adr_kos pKos1 = createElmKos(k1);
    tambahKosKeList(LK, pKos1);

    elmKamar km1;
    km1.info.nomor = "101";
    km1.info.harga = 750000;
    km1.info.terisi = false;
    tambahKamar(pKos1, km1);

    elmKamar km2;
    km2.info.nomor = "102";
    km2.info.harga = 800000;
    km2.info.terisi = false;
    tambahKamar(pKos1, km2);

    Kos k2;
    k2.nama = "Pondok_Hijau";
    k2.lokasi = "Sukapura";
    k2.kategori = "Putri";
    k2.kontak = "082114559012";
    k2.jml_kamar = 0;
    k2.sarana = {false, true, false, true, false, false, false};
    adr_kos pKos2 = createElmKos(k2);
    tambahKosKeList(LK, pKos2);

    elmKamar km3;
    km3.info.nomor = "201";
    km3.info.harga = 650000;
    km3.info.terisi = false;
    tambahKamar(pKos2, km3);

    Penghuni h1;
    h1.nama = "Raka";
    h1.komplain = "Lampu kamar mandi mati";
    h1.pembayaran = 750000;
    h1.listrik = 50000;
    h1.statusBayar = true;
    adr_penghuni p = createElmPenghuni(h1);
    tambahPenghuniKeList(LP, p);

    Penghuni h2;
    h2.nama = "Dina";
    h2.komplain = "";
    h2.pembayaran = 800000;
    h2.listrik = 60000;
    h2.statusBayar = false;
    adr_penghuni q = createElmPenghuni(h2);
    tambahPenghuniKeList(LP, q);

    Penghuni h3;
    h3.nama = "Fajar";
    h3.komplain = "Keran bocor";
    h3.pembayaran = 650000;
    h3.listrik = 40000;
    h3.statusBayar = true;
    adr_penghuni r = createElmPenghuni(h3);
    tambahPenghuniKeList(LP, r);

    checkInPenghuni(LK, pKos1, "101", p);
    checkInPenghuni(LK, pKos1, "102", q);
    checkInPenghuni(LK, pKos2, "201", r);
}

int main() {
    // 1. inisiasi
    List_kos LK;
    List_penghuni LP;
    createListKos(LK);
    createListPenghuni(LP);
    isiDataDummy(LK, LP);
    Kos data;
    int pilih;

    do {
        system("cls"); // bersihkan layar sebelum menu ditampilkan (Windows cmd only)

        // Tampilkan Menu
        cout << "\n>>>>>>>>>>>>>> MENU PENDATAAN KOS SINAR REMBULAN <<<<<<<<<<<<<<<\n";
        cout << "1. Tambah Kos\n";
        cout << "2. Tambah Kamar ke Kos\n";
        cout << "3. Tambah Penghuni\n";
        cout << "4. Check-in Penghuni ke Kamar\n";
        cout << "5. Check-out Penghuni\n";
        cout << "6. Tampil Semua Kos dengan penghuni\n";
        cout << "7. Tampil List Kos \n";
        cout << "8. Tampil List Penghuni\n";
        cout << "9. Tampil Anggota di Kos Tertentu\n";
        cout << "10. Tampil Komplain\n";
        cout << "11. Hapus Kos\n";
        cout << "12. Hapus Penghuni\n";
        cout << "13. Cari Kos berdasarkan Lokasi\n";
        cout << "14. Cari Kos berdasarkan Kategori\n";
        cout << "15. Cari Kamar Penghuni\n";
        cout << "16. Tampil Penghuni Nunggak\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        // 2. Logika Percabangan (Menu Handler)
        switch (pilih) {
            case 1: {
                // insertKosLast
                system("cls");
                insertKosLast(LK, data);
                cout << "Kos berhasil ditambahkan.\n";
                break;
            }
            case 2: {
                // B. Input Kamar ke Kos Tertentu
                system("cls");
                string namaKos;
                cout << "Nama Kos: "; 
                cin >> namaKos;
                adr_kos K = cariKos(LK, namaKos);
                if (K == nullptr) {
                    cout << "Kos tidak ditemukan.\n";
                } else {
                    elmKamar dataKamar;
                    cout << "Nomor Kamar: ";
                    cin >> dataKamar.info.nomor;

                    if (cariKamarByNomor(K, dataKamar.info.nomor) != nullptr){
                        cout << "Nomor kamar sudah digunakan di kos tersebut.\n";
                    } else {
                        cout << "Harga: ";
                        cin >> dataKamar.info.harga;

                        dataKamar.info.terisi = false;
                        tambahKamar(K, dataKamar);

                        cout << "Kamar berhasil ditambahkan.\n";
                    }
                }
                break;
            }
            case 3: {
                // C. Input Penghuni Baru
                system("cls");
                Penghuni dataPenghuni;
                insertPenghuniLast(LP, dataPenghuni);
                cout << "Penghuni berhasil ditambahkan.\n";
                break;
            }
            case 4: {
                // D. Check-in Penghuni
                system("cls");
                string namaKos, noKamar, namaPenghuni;
                cout << "Nama Kos: "; 
                cin >> namaKos;
                cout << "Nomor Kamar: "; 
                cin >> noKamar;
                cout << "Nama Penghuni: "; 
                cin >> namaPenghuni;

                adr_kos K = cariKos(LK, namaKos);
                adr_penghuni P = cariPenghuni(LP, namaPenghuni);

                if (K == nullptr || P == nullptr) {
                    cout << "Data kos atau penghuni tidak ditemukan.\n";
                } else if (checkInPenghuni(LK, K, noKamar, P)) {
                    cout << "Check-in berhasil.\n";
                } else {
                    cout << "Check-in gagal (kamar tidak ditemukan atau sudah terisi).\n";
                }
                break;
            }
            case 5: {
                // E. Check-out Penghuni
                system("cls");
                string namaKos, noKamar, namaPenghuni;
                cout << "Nama Kos: "; 
                cin >> namaKos;
                cout << "Nomor Kamar: "; 
                cin >> noKamar;
                cout << "Nama Penghuni: "; 
                cin >> namaPenghuni;

                adr_kos K = cariKos(LK, namaKos);
                adr_penghuni P = cariPenghuni(LP, namaPenghuni);

                if (K == nullptr || P == nullptr) {
                    cout << "Data kos atau penghuni tidak ditemukan.\n";
                } else if (checkOutPenghuni(K, noKamar, P)) {
                    cout << "Check-out berhasil.\n";
                } else {
                    cout << "Check-out gagal.\n";
                }
                break;
            }
            case 6:
                system("cls");
                tampilSemuaKos(LK);
                break;
            case 7:
                system("cls");
                tampilListKos(LK);
                break;
            case 8:
                system("cls");
                tampilListPenghuni(LP);
                break;
            case 9: {
                // Logika tampil anggota kos
                // Tampilkan dulu daftar nama kos menyamping, biar user tau opsi
                system("cls");
                cout << "Daftar Kos:" << endl;
                if (LK.first == nullptr){
                    cout << "Belum ada data kos" << endl;
                }else{
                    adr_kos p = LK.first;
                    while (p != nullptr){
                        cout << "- " << p->info.nama << endl;
                        p = p->next;
                    }
                }

                string namaKos;
                cout << "Nama Kos: "; 
                cin >> namaKos;
                adr_kos K = cariKos(LK, namaKos);
                if (K == nullptr) {
                    cout << "Kos tidak ditemukan.\n";
                }else {
                    cout << endl;
                    tampilAnggotaKos(K);
                    cout << endl;
                }
                break;
            }
            case 10:
                system("cls");
                tampilKomplain(LP);
                break;
            case 11: {
                // Hapus Kos
                system("cls");
                string namaKos;
                cout << "Nama Kos: "; 
                cin >> namaKos;
                adr_kos K = cariKos(LK, namaKos);
                if (K == nullptr) {
                    cout << "Kos tidak ditemukan.\n";
                } else {
                    hapusKos(LK, namaKos);
                    cout << "Kos berhasil dihapus.\n";
                }
                break;
            }
            case 12: {
                // Hapus Penghuni
                system("cls");
                string namaPenghuni;
                cout << "Nama Penghuni: "; 
                cin >> namaPenghuni;
                adr_penghuni P = cariPenghuni(LP, namaPenghuni);
                if (P == nullptr) {
                    cout << "Penghuni tidak ditemukan.\n";
                } else {
                    hapusPenghuni(LP, LK, namaPenghuni);
                    cout << "Penghuni berhasil dihapus.\n";
                }
                break;
            }
            case 13: {
                // Cari Kos by Lokasi
                system("cls");
                string lokasi;
                cout << "Masukkan Lokasi (contoh: Sukabirus / Sukapura): ";
                cin >> lokasi;
                cout << endl;
                cariKosByLokasi(LK, lokasi);
                break;
            }
            case 14: {
                // Cari Kos by Kategori
                system("cls");
                string kategori;
                cout << "Masukkan Kategori (Putra / Putri / Mix): ";
                cin >> kategori;
                cout << endl;
                cariKosByKategori(LK, kategori);
                break;
            }
            case 15: {
                // Cari Kamar berdasarkan Nama Penghuni
                system("cls");
                string namaPenghuni;
                cout << "Nama Penghuni: ";
                cin >> namaPenghuni;
                adr_kamar kmr = cariKamar(LK, namaPenghuni);
                if (kmr == nullptr) {
                    cout << "Penghuni \"" << namaPenghuni << "\" belum menempati kamar mana pun.\n";
                } else {
                    cout << "Ditemukan di Kamar Nomor: " << kmr->info.nomor << endl;
                    cout << "Harga Kamar: " << kmr->info.harga << endl;
                }
                break;
            }
            case 16: {
                // Tampil Penghuni yang Nunggak
                system("cls");
                cout << "=== Daftar Penghuni Belum Bayar ===\n\n";
                tampilPenghuniNunggak(LP);
                break;
            }
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }

        // menunggu input user 
        // dan kembali ke menu
        if (pilih != 0) {
            system("pause");
        }

    } while (pilih != 0);

    return 0;
}
