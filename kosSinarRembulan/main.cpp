#include <iostream>
#include "Func.h"
#include "Main.h"

using namespace std;

int main() {
    // 1. inisiasi
    List_kos LK;
    List_penghuni LP;
    createListKos(LK);
    createListPenghuni(LP);
    Kos data;
    int pilih;

    do {
        // Tampilkan Menu
        cout << "\n========== MENU PENDATAAN KOS SINAR REMBULAN ==========\n";
        cout << "1. Tambah Kos\n";
        cout << "2. Tambah Kamar ke Kos\n";
        cout << "3. Tambah Penghuni\n";
        cout << "4. Check-in Penghuni ke Kamar\n";
        cout << "5. Check-out Penghuni\n";
        cout << "6. Tampil Semua Kos (detail)\n";
        cout << "7. Tampil List Kos (ringkas)\n";
        cout << "8. Tampil List Penghuni\n";
        cout << "9. Tampil Anggota di Kos Tertentu\n";
        cout << "10. Tampil Komplain\n";
        cout << "11. Hapus Kos\n";
        cout << "12. Hapus Penghuni\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        // 2. Logika Percabangan (Menu Handler)
        switch (pilih) {
            case 1: {
                // insertKosLast() sudah memanggil isiDataKos() di dalamnya,
                // jadi di sini TIDAK perlu panggil isiDataKos() lagi (kalau dipanggil
                // dua-duanya, user akan diminta input nama kos 2x).
                insertKosLast(LK, data);
                cout << "Kos berhasil ditambahkan.\n";
                break;
            }
            case 2: {
                // B. Input Kamar ke Kos Tertentu
                string namaKos;
                cout << "Nama Kos: "; cin >> namaKos;
                adr_kos K = cariKos(LK, namaKos);
                if (K == nullptr) {
                    cout << "Kos tidak ditemukan.\n";
                } else {
                    elmKamar dataKamar;
                    cout << "Nomor Kamar: "; cin >> dataKamar.info.nomor;
                    cout << "Harga: "; cin >> dataKamar.info.harga;
                    dataKamar.info.terisi = false;
                    tambahKamar(K, dataKamar);
                    cout << "Kamar berhasil ditambahkan.\n";
                }
                break;
            }
            case 3: {
                // C. Input Penghuni Baru
                // insertPenghuniLast() sudah memanggil isiDataPenghuni() di dalamnya.
                Penghuni dataPenghuni;
                insertPenghuniLast(LP, dataPenghuni);
                cout << "Penghuni berhasil ditambahkan.\n";
                break;
            }
            case 4:
            case 5: {
                // D/E. Check-in / Check-out
                string namaKos, noKamar, namaPenghuni;
                cout << "Nama Kos: "; cin >> namaKos;
                cout << "Nomor Kamar: "; cin >> noKamar;
                cout << "Nama Penghuni: "; cin >> namaPenghuni;

                adr_kos K = cariKos(LK, namaKos);
                adr_penghuni P = cariPenghuni(LP, namaPenghuni);

                if (K == nullptr || P == nullptr) {
                    cout << "Data tidak ditemukan.\n";
                } else if (pilih == 4) {
                    checkInPenghuni(K, noKamar, P);
                    cout << "Check-in berhasil.\n";
                } else {
                    checkOutPenghuni(K, noKamar, P);
                    cout << "Check-out berhasil.\n";
                }
                break;
            }
            case 6:
                tampilSemuaKos(LK);
                break;
            case 7:
                tampilListKos(LK);
                break;
            case 8:
                tampilListPenghuni(LP);
                break;
            case 9: {
                // Logika tampil anggota kos
                string namaKos;
                cout << "Nama Kos: "; cin >> namaKos;
                adr_kos K = cariKos(LK, namaKos);
                if (K == nullptr) cout << "Kos tidak ditemukan.\n";
                else tampilAnggotaKos(K);
                break;
            }
            case 10:
                tampilKomplain(LP);
                break;
            case 11: {
                // Hapus Kos
                string namaKos;
                cout << "Nama Kos: "; cin >> namaKos;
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
                string namaPenghuni;
                cout << "Nama Penghuni: "; cin >> namaPenghuni;
                adr_penghuni P = cariPenghuni(LP, namaPenghuni);
                if (P == nullptr) {
                    cout << "Penghuni tidak ditemukan.\n";
                } else {
                    hapusPenghuni(LP, LK, namaPenghuni);
                    cout << "Penghuni berhasil dihapus.\n";
                }
                break;
            }
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);

    return 0;
}