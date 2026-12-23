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
                isiDataKos(data);
                insertKosLast(LK, data);
                cout << "Kos berhasil ditambahkan.\n";
            }
            case 2:
                // B. Input Kamar ke Kos Tertentu
                cout << "Nama Kos: "; cin >> namaKos;
                K = cariKos(LK, namaKos);
                if (K == nullptr){
                    cout << "Kos tidak ditemukan.\n" 
                }
                elmKamar data;
                cout << "Nomor Kamar: "; cin >> data.info.nomor;
                cout << "Harga: "; cin >> data.info.harga;
                data.info.terisi = false;
                tambahKamar(K, data);
                
            case 3:
                // C. Input Penghuni Baru
                Penghuni data;
                cout << "Nama: "; cin >> data.nama;
                cout << "Pembayaran: "; cin >> data.pembayaran;
                cout << "Listrik: "; cin >> data.listrik;
                cout << "Status Bayar (1/0): "; cin >> data.statusBayar;
                cout << "Komplain (- jika tidak ada): "; cin >> data.komplain;
                if (data.komplain == "-") data.komplain = "";
                insertPenghuniLast(LP, data);
                
            case 4:
                // D. Check-in
                
            case 5:
                // E. Check-out
                cout << "Nama Kos: "; cin >> namaKos;
                cout << "Nomor Kamar: "; cin >> noKamar;
                cout << "Nama Penghuni: "; cin >> nama;
                K = cariKos(LK, namaKos);
                P = cariPenghuni(LP, nama);
                if (K == nullptr || P == nullptr) { cout << "Data tidak ditemukan.\n";  }
                if (pilih == 4) checkInPenghuni(K, noKamar, P);
                else checkOutPenghuni(K, noKamar, P);
            case 6:
                tampilSemuaKos(LK)
            case 7:
                tampilListKos(LK);
            case 8:
                tampilListPenghuni(LP);
            case 9:
                // Logika tampil anggota kos
                cout << "Nama Kos: "; cin >> namaKos;
                tampilAnggotaKos(cariKos(LK, namaKos));
                
            case 10:
                tampilKomplain(LP);
                
            case 11:
                // Hapus Kos
                cout << "Nama Kos: "; cin >> namaKos;
                K = cariKos(LK, namaKos);
                if (K == nullptr) { cout << "Kos tidak ditemukan.\n";  }
                hapusKos(LK, namaKos);
                if (K->prev != nullptr) { // hapusKos belum menangani tengah/akhir
                    K->prev->next = K->next;
                    if (K->next != nullptr) K->next->prev = K->prev;
                    else LK.last = K->prev;
                }
                
            case 12:
                // Hapus Penghuni
                // hapusPenghuni() bisa crash (cariKamar), jadi dilepas langsung di sini
                cout << "Nama Penghuni: "; cin >> nama;
                P = cariPenghuni(LP, nama);
                if (P == nullptr) { cout << "Penghuni tidak ditemukan.\n";  }
                if (P->prev != nullptr) P->prev->next = P->next;
                else LP.first = P->next;
                if (P->next != nullptr) P->next->prev = P->prev;
                else LP.last = P->prev;
                
            case 0:
                cout << "Program selesai.\n";
                
            case 0:
                cout << "Program selesai.\n";
                
            default:
                cout << "Pilihan tidak valid.\n";
        }

    } while (pilih != 0);

    return 0;
}