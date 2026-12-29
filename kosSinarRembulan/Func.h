#ifndef FUNC_H_INCLUDED
#define FUNC_H_INCLUDED
#include <iostream>
#include "Main.h"
using namespace std;

// LIST

void createListKos(List_kos &L);
void createListPenghuni(List_penghuni &L);
bool isEmptyPenghuni(List_penghuni L);
bool isFullKos(adr_kos K);              // cek semua kamar K->down terisi
int  kamarKosong(adr_kos K);            // hitung kamar yang belum terisi

adr_kos createElmKos(Kos data);
adr_penghuni createElmPenghuni(Penghuni data);

// INSERT

void isiDataKos(Kos &data);
void insertKosLast(List_kos &L, Kos data);
void insertPenghuniLast(List_penghuni &L, Penghuni data);
void tambahKamar(adr_kos K, elmKamar data);              // tambah kamar baru (kosong) di suatu kos


// kamar

bool checkInPenghuni(List_kos LK, adr_kos K, string noKamar, adr_penghuni P);  // isi kamar dengan penghuni // return bool untuk mengecek apakah hasilnya berhasil atau gagal
bool checkOutPenghuni(adr_kos K, string noKamar, adr_penghuni p);  // kosongkan kamar / return bool untuk mengecek apakah hasilnya berhasil atau gagal

// DELETE
void hapusSemuaKamar(adr_kos K);
void hapusKos(List_kos &L, string namaKos);
void hapusKamar(adr_kos K, string noKamar);
void hapusPenghuni(List_penghuni &L, List_kos &k, string namaPenghuni);

// SEARCH

adr_kos      cariKos(List_kos L, string namaKos);
adr_kamar    cariKamar(List_kos L, string namaPenghuni);           // cari kamar di SELURUH kos berdasarkan nama penghuninya
adr_kamar    cariKamarByNomor(adr_kos K, string noKamar);          // cari kamar di SATU kos berdasarkan nomor kamar
adr_penghuni cariPenghuni(List_penghuni L, string namaPenghuni);
bool         cekAnggotaDiKos(adr_kos K, string namaPenghuni);     // telusuri K->down->next
bool         isNamaKosTerpakai(List_kos L, string namaKos);        // cek duplikat nama kos sebelum insert
bool         isNamaPenghuniTerpakai(List_penghuni L, string namaPenghuni); // cek duplikat nama penghuni sebelum insert
void         cariKosByLokasi(List_kos L, string lokasi);           // tampilkan semua kos di lokasi tertentu
void         cariKosByKategori(List_kos L, string kategori);       // tampilkan semua kos dengan kategori tertentu
void         tampilPenghuniNunggak(List_penghuni L);               // tampilkan semua penghuni yang belum bayar
bool         isNunggak(Penghuni data);

//
int  totalPendapatan(List_kos L);           // jumlah pembayaran semua penghuni per kos
int  jumlahPenghuniDiKos(adr_kos K);
void tampilKomplain(List_penghuni L);
void tampilSemuaKos(List_kos L);
void tampilListKos(List_kos L);
void tampilListPenghuni(List_penghuni L);
void tampilAnggotaKos(adr_kos K);
void tampilSarana(Include s);
void isiDataKos(Kos &data);


#endif // FUNC_H_INCLUDED
/*

// TANGGAL / NUNGGAK (kalau pakai elmTanggal)

bool isLewat(elmTanggal t1, elmTanggal t2);                       // t1 setelah t2?
bool isNunggak(elmTanggal jatuhTempo, elmTanggal sekarang, bool sudahBayar);
int  selisihBulan(elmTanggal t1, elmTanggal t2);
elmTanggal getTanggalSekarang();                                  // kalau pakai <ctime>

*/
// Print data + debug
