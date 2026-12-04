#ifndef MAIN_H_INCLUDED
#define MAIN_H_INCLUDED
#include <iostream>
//#include <datetimeapi.h>

using namespace std;

typedef struct Kos      *adr_kos;       // node List Parent (List 1: semua kos)
typedef struct Penghuni *adr_penghuni;  // node List Child  (List 2: semua penghuni)
typedef struct Kamar    *adr_kamar;     // node penghubung (Kamar)

// Data

struct Include{
    bool ac;
    bool wifi;
    bool WC;          // true = dalam, false = luar
    bool kasur;
    bool waterHeater;
    bool lemari;
    bool meja;
};

struct Kos{
    string     nama;
    string     lokasi;
    string     kategori;
    string     kontak;
    Include    sarana;
    int        jml_kamar;
};

struct Penghuni{
    string     nama;
    string     komplain;
    int        pembayaran;
    int        listrik;
    bool       statusBayar;    //status pembayaran true = sudah membayar, false = nunggak/peringatan
};

struct Kamar{
    string     nomor;      // nomor/kode kamar, mis. "A1"
    bool       terisi;     // true kalau ada penghuninya
    int        harga;       // harga sewa kamar ini (opsional, bisa beda per kamar)
    int        time();        
};

// ELM

struct elmKos{
    Kos   info;
    adr_kos  next;
    adr_kos  prev;
    adr_kamar down;     // turun ke kamar pertama milik kos ini
};

struct elmPenghuni{
    Penghuni info;
    adr_penghuni next;
    adr_penghuni prev;
};

struct elmKamar{
    Kamar     info;
    adr_penghuni penghuni;  // panah oranye nyilang -> nunjuk ke node Penghuni (NULL kalau kosong)
    adr_kamar    next;      // ke kamar berikutnya dalam kos yang sama (turun)
};

// ============================
// HEADER LIST
// ============================
struct List_kos{
    adr_kos first;
    adr_kos last;
    int     jml;
};

struct List_penghuni{
    adr_penghuni first;
    adr_penghuni last;
    int     jml;
};

#endif
#endif // MAIN_H_INCLUDED
