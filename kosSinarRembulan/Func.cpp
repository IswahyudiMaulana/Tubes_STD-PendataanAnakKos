#include <iostream>
#include "Func.h"
#include "Main.h"

using namespace std;

// LIST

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
bool isEmptyKos(List_kos L){
    return L.first == nullptr;
}; 
bool isEmptyPenghuni(List_penghuni L){
    return (L.first == nullptr);
};
bool isFullkos(adr_kos K){
    adr_kamar p;
    p = K->down;
    while (p  && p->info.terisi != false){
        p = p->next;
    }
    if (p == nullptr){
        return false;
    }else{
        return true;
    }
}              
int  kamarKosong(adr_kos K){
    int total = 0;
    adr_kamar p;
    p = K->down;
    while (p){
        if (p->info.terisi){
            total++;
        }
        p = p->next;
    }
    return total;
}            // hitung kamar yang belum terisi


adr_kos createElmKos(Kos data){
    adr_kos p;
    p = new elmKos;
    p->info.jml_kamar = data.jml_kamar;
    p->info.kategori = data.kategori;
    p->info.kontak = data.kontak;
    p->info.lokasi = data.lokasi;
    p->info.nama = data.nama;
    p->info.sarana = data.sarana;
    p->next = nullptr;
    p->prev = nullptr;
    p->down = nullptr;
    return p;
}
adr_penghuni createElmPenghuni(Penghuni data){
    adr_penghuni p;
    p = new elmPenghuni;
    
    p->info.nama = data.nama;
    p->info.komplain = data.komplain;
    p->info.pembayaran = data.pembayaran;
    p->info.listrik = data.listrik;
    p->info.statusBayar = data.statusBayar;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// INSERT

void insertKosLast(List_kos &L, Kos data){
    adr_kos p;
    p = createElmKos(data);

    if (isEmptyKos(L)){
        L.first = p;
        L.last = p;
    }else{
        p->prev=L.last;
        L.last -> next ; p;
        L.last = p; 
    }
};
void insertPenghuniLast(List_penghuni &L, Penghuni data){
    adr_penghuni p;
    
    p = createElmPenghuni(data);
    if (isEmptyPenghuni(L)){
        L.first = nullptr;
        L.last = nullptr;
    }else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
};
void tambahKamar(adr_kos K, elmKamar data){
    if (K == nullptr) return;
    adr_kamar p = new elmKamar;
    p->info = data.info;
    p->penghuni = nullptr;
    p->next = nullptr;

    if (K->down == nullptr){
        K->down = p;
    } else {
        adr_kamar q = K->down;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
};              // tambah kamar baru (kosong) di suatu kos

// kamar

void checkInPenghuni(adr_kos K, string noKamar, adr_penghuni P){
    adr_kamar Room;
    if (Room != nullptr && P != nullptr){
        Room = K->down;

        while (Room != nullptr){
            if(Room ->info.nomor == noKamar){
                if(Room->info.terisi == false){
                    Room->penghuni = P;
                    Room->info.terisi = true;
                }
            }
            Room = Room->next;
        }
    }
};  // isi kamar dengan penghuni
void checkOutPenghuni(adr_kos K, string noKamar, adr_penghuni p){
    adr_kamar Room;

    if (Room != nullptr && p != nullptr){
        Room = K->down;

        while (Room != nullptr){
            if (Room->info.nomor == noKamar){
                if (Room->info.terisi == true){
                    Room->penghuni = nullptr;
                    Room->info.terisi = false;
                }
            }
            Room  = Room->next;
        }
    }
};                 // kosongkan kamar


// DELETE

void hapusKos(List_kos &L, string namaKos){
    //perlu pengganti
    adr_kos roomHapus;
    adr_kamar room;

    roomHapus = cariKos(L,namaKos);
    if (roomHapus !=nullptr){
        if(roomHapus == L.first && roomHapus ==L.last){
            L.first = nullptr;
            L.last = nullptr;
        }else if(roomHapus == L.first){
            L.first = roomHapus->next;
            L.first->prev = nullptr;
        }
    }
};
void hapusPenghuni(List_penghuni &L, string namaPenghuni){
    adr_penghuni hapus;

    hapus = cariPenghuni(L, namaPenghuni);
    if (hapus != nullptr){
        if (hapus == L.first && hapus == L.last){
            L.first = nullptr;
            L.last = nullptr;
        } else if (hapus == L.first){
            L.first = hapus->next;
            L.first->prev = nullptr;
        } else if (hapus == L.last){
            L.last = hapus->prev;
            L.last->next = nullptr;
        } else {
            hapus->prev->next = hapus->next;
            hapus->next->prev = hapus->prev;
        }
        hapus->next = nullptr;
        hapus->prev = nullptr;
    }
};

// SEARCH

adr_kos cariKos(List_kos L, string namaKos){
    adr_kos P;

    while(P!=nullptr){
        if(P->info.nama ==namaKos ){
            return P;
        }
        P = P->next;
    }
    return nullptr;
};
adr_penghuni cariPenghuni(List_penghuni L, string namaPenghuni){
    adr_penghuni p;

    while (p != nullptr){
        if (p->info.nama == namaPenghuni){
            return p;
        }
        p = p->next;
    }
    return nullptr;
};

bool cekAnggotaDiKos(adr_kos K, string namaPenghuni){
    adr_kamar P;

    if(K!=nullptr){
        P = K->down;
        
        while (P !=nullptr){
            if (P ->penghuni !=nullptr){
                if(P->penghuni->info.nama == namaPenghuni){
                    return true;
                }
            }
            P=P->next;
        }
    }else {
        return false;
    }
};     // telusuri K->down->next

/* ============================
// TANGGAL / NUNGGAK (kalau pakai elmTanggal)
// ============================
bool isLewat(elmTanggal t1, elmTanggal t2){

};                       // t1 setelah t2?
bool isNunggak(elmTanggal jatuhTempo, elmTanggal sekarang, bool sudahBayar){

};
int  selisihBulan(elmTanggal t1, elmTanggal t2){
};
elmTanggal getTanggalSekarang(){
    
};                                  */// kalau pakai <ctime>

/// ============================
// QUERY / LAPORAN
// ============================
int  totalPendapatan(List_kos L){
    adr_kos Rembulan;
    adr_kamar room;
    int total;

    total = 0;
    Rembulan = L.first;

    while(Rembulan != nullptr){
        room = room->next;
        
        while(room !=nullptr){
            if(room->penghuni !=nullptr){
                if (room->penghuni->info.statusBayar == true){
                    total = total + room->penghuni->info.pembayaran;
                }
            }
            room = room->next;

        }
        room = room ->next;
    }
    return total;
};           // jumlah pembayaran semua penghuni per kos
int  jumlahPenghuniDiKos(adr_kos K){
    int total=0;
    adr_kamar q = K->down;
    while(q){
        if (q->penghuni !=nullptr){
            total++;
        }
    }
};
void tampilKomplain(List_penghuni L);
void tampilSemuaKos(List_kos L);

// ============================
// PRINT / TRAVERSE (debug)
// ============================
void tampilListKos(List_kos L);
void tampilListPenghuni(List_penghuni L);
void tampilAnggotaKos(adr_kos K);



