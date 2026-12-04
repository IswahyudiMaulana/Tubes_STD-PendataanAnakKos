#include <iostream>
#include "Func.h"
#include "Main.h"

using namespace std;

// ============================
// CREATE & CEK KONDISI LIST
// ============================
void createListKos(List_kos &L){
    L.first = nullptr;
    L.last = nullptr;
    L.jml = 0;
};
void createListPenghuni(List_penghuni &L){
    L.first = nullptr;
    L.last = nullptr;
    L.jml = 0;
};
bool isEmptyKos(List_kos L);
bool isEmptyPenghuni(List_penghuni L);
bool isFullKos(adr_kos K);              // cek semua kamar K->down terisi
int  kamarKosong(adr_kos K);            // hitung kamar yang belum terisi

// ============================
// CREATE NODE
// ============================
adr_kos      createNodeKos(elmKos data);
adr_penghuni createNodePenghuni(elmPenghuni data);

// ============================
// INSERT
// ============================
void insertKosLast(List_kos &L, elmKos data);
void insertPenghuniLast(List_penghuni &L, elmPenghuni data);
void tambahKamar(adr_kos K, elmKamar data);              // tambah kamar baru (kosong) di suatu kos

// ============================
// RELASI KOS <-> PENGHUNI (lewat Kamar)
// ============================
void checkInPenghuni(adr_kos K, string noKamar, adr_penghuni P);  // isi kamar dengan penghuni
void checkOutPenghuni(adr_kos K, string noKamar);                 // kosongkan kamar

// ============================
// DELETE
// ============================
void hapusKos(List_kos &L, string namaKos);
void hapusPenghuni(List_penghuni &L, string namaPenghuni);

// ============================
// SEARCH
// ============================
adr_kos      cariKos(List_kos L, string namaKos);
adr_penghuni cariPenghuni(List_penghuni L, string namaPenghuni);
bool         cekAnggotaDiKos(adr_kos K, string namaPenghuni);     // telusuri K->down->next

/*/ ============================
// TANGGAL / NUNGGAK (kalau pakai elmTanggal)
// ============================
bool isLewat(elmTanggal t1, elmTanggal t2);                       // t1 setelah t2?
bool isNunggak(elmTanggal jatuhTempo, elmTanggal sekarang, bool sudahBayar);
int  selisihBulan(elmTanggal t1, elmTanggal t2);
elmTanggal getTanggalSekarang();                                  // kalau pakai <ctime>

*/// ============================
// QUERY / LAPORAN
// ============================
int  totalPendapatan(List_kos L);           // jumlah pembayaran semua penghuni per kos
int  jumlahPenghuniDiKos(adr_kos K);
void tampilKomplain(List_penghuni L);
void tampilSemuaKos(List_kos L);

// ============================
// PRINT / TRAVERSE (debug)
// ============================
void tampilListKos(List_kos L);
void tampilListPenghuni(List_penghuni L);
void tampilAnggotaKos(adr_kos K);



#endif // FUNC_H_INCLUDED
