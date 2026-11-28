#ifndef MAIN_H_INCLUDED
#define MAIN_H_INCLUDED
#include <iostream>
using namespace std;

typedef struct Penghuni *adr_penghuni; 
typedef struct kos *adr_kos; 

//adt
struct Include{
    bool   ac;
    bool   wifi;
    bool   WC; // true = kamar mandi dalam, false = kamar mandi luar
    bool   kasur;
    bool   waterHeater;
    bool   lemari;
    bool   meja;
};

struct Penghuni{
    string nama;
    string komplain;
    int    pembayaran;
    int    listrik;
    bool   status;
};

struct kos{
    string  nama;
    string  lokasi;
    string  kategori;
    string  kontak;
    Include sarana;
    int     jml_kamar;
};

struct Penghuni_kos{
    Penghuni info;
};

struct List_penguni{

};

struct List_kos{

};

//fungsi
void createListKos();
void createList();
bool isEmpty_Kos ();
bool isEmpty_Penghuni();
bool isFullKos();
void TambahPenghuni();
void TambahKos();
void hapusPenghuni();
int totalPendapatan();


//search
adr_penghuni CariPenghuni ();



#endif // MAIN_H_INCLUDED
