#include <iostream>
#include "Func.h"
#include "Main.h"

using namespace std;

int main() {
    // 1. Inisialisasi List (Parent & Child)
    List_kos LK;
    List_penghuni LP;
    createListKos(LK);
    createListPenghuni(LP);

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
        cout << "Pilih: "; cin >> pilih;
        cin.ignore();

        // 2. Logika Percabangan (Menu Handler)
        switch (pilih) {
            case 1: {
                // A. Input Kos
                break;
            }
            case 2:
                // B. Input Kamar ke Kos Tertentu
                break;
            case 3:
                // C. Input Penghuni Baru
                break;
            case 4:
                // D. Check-in
                break;
            case 5:
                // E. Check-out
                break;
            case 6:
                tampilSemuaKos(LK);
                break;
            case 7:
                tampilListKos(LK);
                break;
            case 8:
                tampilListPenghuni(LP);
                break;
            case 9:
                // Logika tampil anggota kos
                break;
            case 10:
                tampilKomplain(LP);
                break;
            case 11:
                // Hapus Kos
                break;
            case 12:
                // Hapus Penghuni
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
                break;
        }

    } while (pilih != 0);

    return 0;
}
