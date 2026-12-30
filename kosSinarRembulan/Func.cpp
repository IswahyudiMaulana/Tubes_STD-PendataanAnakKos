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
bool isFullKos(adr_kos K){
    adr_kamar p;

    if (K == nullptr || K->down == nullptr){
        return false;
    }

    p = K->down;
    while (p != nullptr){
        if (p->info.terisi == false){
            return false;
        }
        p = p->next;
    }

    return true;
}        
int  kamarKosong(adr_kos K){
    if (K == nullptr) {
        return 0;
    }
    int total = 0;
    adr_kamar p;
    p = K->down;
    while (p){
        if (!(p->info.terisi)){
            total++;
        }
        p = p->next;
    }
    return total;
}            // hitung kamar yang belum terisi


adr_kos createElmKos(Kos data){
    adr_kos p;
    p = new elmKos; // alokasi
    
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

void isiDataKos(Kos &data) {
    cout << "Nama Kos: "; 
    cin >> data.nama;
    cout << "Lokasi: "; 
    cin >> data.lokasi;
    cout << "Kategori (Putra, Putri, Mix): "; 
    cin >> data.kategori;
    cout << "Kontak: "; 
    cin >> data.kontak;
    data.jml_kamar = 0;
    
    cout << "--- Input Sarana (1=Ya, 0=Tidak) ---" << endl;
    cout << "AC: "; 
    cin >> data.sarana.ac;
    cout << "WiFi: "; 
    cin >> data.sarana.wifi;
    cout << "WC Dalam: "; 
    cin >> data.sarana.WC;
    cout << "Kasur: "; 
    cin >> data.sarana.kasur;
    cout << "Water Heater: "; 
    cin >> data.sarana.waterHeater;
    cout << "Lemari: "; 
    cin >> data.sarana.lemari;
    cout << "Meja: "; 
    cin >> data.sarana.meja;
}

void isiDataPenghuni(Penghuni &data){
    cout << "Nama Kos: "; 
    cin >> data.nama;
    cout << "Komplain: "; 
    cin >> data.komplain;
    cout << "Pembayaran Kos: "; 
    cin >> data.pembayaran;
    cout << "Pembayaran Listrik: "; 
    cin >> data.listrik;
    cout<<"--- Status Pembayaran (1: Ya, 0: Tidak) ---" << endl;
    cin>>data.statusBayar;
}

void insertKosLast(List_kos &L, Kos data){
    adr_kos p;
    isiDataKos(data);

    if (isNamaKosTerpakai(L, data.nama)){
        cout << "Nama Kos \"" << data.nama << "\" sudah terpakai. Data tidak ditambahkan.\n";
        return;
    }

    p = createElmKos(data);

    if (isEmptyKos(L)){
        L.first = p;
        L.last = p;
    }else{
        p->prev=L.last;
        L.last->next = p;
        L.last = p; 
    }
    L.jml++;
}
void insertPenghuniLast(List_penghuni &L, Penghuni data){
    adr_penghuni p;
    isiDataPenghuni(data);

    if (isNamaPenghuniTerpakai(L, data.nama)){
        cout << "Nama Penghuni \"" << data.nama << "\" sudah terpakai. Data tidak ditambahkan.\n";
        return;
    }

    p = createElmPenghuni(data);

    if (isEmptyPenghuni(L)){
        L.first = p;
        L.last = p;
    }else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
    L.jml++;
}
void tambahKamar(adr_kos K, elmKamar data){
    if (K == nullptr) return;
    adr_kamar p = new elmKamar; // alokasi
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
    K->info.jml_kamar++;
}             // tambah kamar baru (kosong) di suatu kos

// kamar

bool checkInPenghuni(List_kos LK, adr_kos K, string noKamar, adr_penghuni P){
    if (K == nullptr || P == nullptr) {
        return false;
    }
    if (cariKamar(LK, P->info.nama) != nullptr) {
        cout << "Penghuni sudah menempati kamar lain.\n";
        return false;
    }

    adr_kamar Room = cariKamarByNomor(K, noKamar);
    if (Room != nullptr && !Room->info.terisi) {
        Room->penghuni = P;
        Room->info.terisi = true;
        return true;
    }
    return false;
}

bool checkOutPenghuni(adr_kos K, string noKamar, adr_penghuni p){
    if (K == nullptr || p == nullptr) {
        return false;
    }

    adr_kamar Room = cariKamarByNomor(K, noKamar);
    if (Room != nullptr && Room->info.terisi && Room->penghuni == p) {
        Room->penghuni = nullptr;
        Room->info.terisi = false;
        return true;
    }
    return false;
}

// DELETE

void hapusKamar(adr_kos K, string noKamar) {
    if (K != nullptr && K->down != nullptr) {
        adr_kamar P = K->down;
        adr_kamar prec = nullptr;

        while (P != nullptr && P->info.nomor != noKamar) {
            prec = P;
            P = P->next;
        }
        if (P != nullptr) {
            if (prec == nullptr) {
                K->down = P->next;
            } else {
                prec->next = P->next;
            }
            P->next = nullptr;
            K->info.jml_kamar--;
            delete P; // delete itu dealokasi
        }
    }
}

void hapusSemuaKamar(adr_kos K){
    if (K == nullptr) {        
        adr_kamar room = K->down;
        while (room != nullptr){
            adr_kamar nextRoom = room->next;
            delete room;
            room = nextRoom;
        }
        K->down = nullptr;
    }
}

void hapusKos(List_kos &L, string namaKos){
    //perlu pengganti penghapus child
    adr_kos roomHapus;
    adr_kamar room;

    roomHapus = cariKos(L,namaKos);
    if (roomHapus !=nullptr){
        hapusSemuaKamar(roomHapus);
        if(roomHapus == L.first && roomHapus ==L.last){
            L.first = nullptr;
            L.last = nullptr;
        }else if(roomHapus == L.first){
            L.first = roomHapus->next;
            L.first->prev = nullptr;
        }else if (roomHapus == L.last){
            L.last = roomHapus->prev;
            L.last->next = nullptr;
        } else {
            roomHapus->prev->next = roomHapus->next;
            roomHapus->next->prev = roomHapus->prev;
        }
        roomHapus->next = nullptr;
        roomHapus->prev = nullptr;
        L.jml--;
    }
    //delete / dealokasi
};
void hapusPenghuni(List_penghuni &L, List_kos &k, string namaPenghuni){
    adr_penghuni hapus;
    adr_kamar kamar;

    kamar = cariKamar(k, namaPenghuni);
    hapus = cariPenghuni(L, namaPenghuni);
    if (hapus != nullptr){
        if (kamar != nullptr){
            kamar->penghuni = nullptr;
            kamar->info.terisi = false;
        }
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
        delete hapus;
        L.jml--;
    } else {
        cout << "Bukan penghuni Kos." << endl;
    }
}
// SEARCH

adr_kos cariKos(List_kos L, string namaKos){
    adr_kos P;

    P=L.first;
    while(P!=nullptr){
        if(P->info.nama ==namaKos ){
            return P;
        }
        P = P->next;
    }
    return nullptr;
};
adr_kamar cariKamarByNomor(adr_kos K, string noKamar){
    adr_kamar p = nullptr;
    if (K != nullptr){
        p = K->down;
        while (p != nullptr && p->info.nomor != noKamar){
            p = p->next;
        }
    }
    return p;
}
adr_kamar cariKamar(List_kos L, string namaPenghuni){
    adr_kamar p = nullptr;
    adr_kos q;
    bool ketemu = false;
    q = L.first;
    while (q && !ketemu){
        p = q->down;
        while(p && !ketemu){
            if (p->penghuni && p->penghuni->info.nama == namaPenghuni){
                ketemu = true;
            }else{
                p = p->next;
            }
        }
        q = q->next;
    }
    return p;
}
adr_penghuni cariPenghuni(List_penghuni L, string namaPenghuni){
    adr_penghuni p;

    p = L.first;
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
        return false;
    }
    return false;
};   

bool isNamaKosTerpakai(List_kos L, string namaKos){
    return cariKos(L, namaKos) != nullptr;
}
bool isNamaPenghuniTerpakai(List_penghuni L, string namaPenghuni){
    return cariPenghuni(L, namaPenghuni) != nullptr;
}
void cariKosByLokasi(List_kos L, string lokasi){
    adr_kos p = L.first;
    bool ketemu = false;
    while (p != nullptr){
        if (p->info.lokasi == lokasi){
            cout << "Nama Kos: " << p->info.nama << endl;
            cout << "Kategori: " << p->info.kategori << endl;
            cout << "Kontak: " << p->info.kontak << endl << endl;
            ketemu = true;
        }
        p = p->next;
    }
    if (!ketemu){
        cout << "Tidak ada kos di lokasi \"" << lokasi << "\".\n";
    }
}
void cariKosByKategori(List_kos L, string kategori){
    adr_kos p = L.first;
    bool ketemu = false;
    while (p != nullptr){
        if (p->info.kategori == kategori){
            cout << "Nama Kos: " << p->info.nama << endl;
            cout << "Lokasi: " << p->info.lokasi << endl;
            cout << "Kontak: " << p->info.kontak << endl << endl;
            ketemu = true;
        }
        p = p->next;
    }
    if (!ketemu){
        cout << "Tidak ada kos dengan kategori \"" << kategori << "\".\n";
    }
}
void tampilPenghuniNunggak(List_penghuni L){
    adr_penghuni p = L.first;
    bool ketemu = false;
    while (p != nullptr){
        if (isNunggak(p->info)){
            cout << "Nama Penghuni: " << p->info.nama << endl;
            cout << "Pembayaran Kos: " << p->info.pembayaran << endl;
            cout << "Pembayaran Listrik: " << p->info.listrik << endl << endl;
            ketemu = true;
        }
        p = p->next;
    }
    if (!ketemu){
        cout << "Tidak ada penghuni yang menunggak.\n";
    }
}

bool isNunggak(Penghuni data){
    if (data.statusBayar == false){
        return true;
    }else{
        return false;
    }
};

int  totalPendapatan(List_kos L){ // jumlah pembayaran semua penghuni per kos
    adr_kos Rembulan;
    adr_kamar room;
    int total;
    
    total = 0;
    Rembulan = L.first;
    while(Rembulan != nullptr){
        room = Rembulan->down;
        
        while(room !=nullptr){
            if(room->penghuni !=nullptr){
                if (room->penghuni->info.statusBayar == true){
                    total = total + room->penghuni->info.pembayaran;
                }
            }
            room = room->next;
        }
        Rembulan = Rembulan->next;
    }
    return total;
};           // jumlah pembayaran semua penghuni per kos
int jumlahPenghuniDiKos(adr_kos K){
    if (K == nullptr) {
        return 0;
    }
    
    int total = 0;
    adr_kamar q = K->down;
    while (q != nullptr) {
        if (q->penghuni != nullptr) {
            total++;
        }
        q = q->next;
    }
    return total;
}
void tampilKomplain(List_penghuni L){ // menampilkan semua komplain yang ada di list penghuni
    adr_penghuni p;
    p = L.first;
    while(p!=nullptr){
        if(p->info.komplain != ""){
            cout << "Nama Penghuni: " << p->info.nama << endl;
            cout << "Komplain: " << p->info.komplain << endl;
        }
        p = p->next;
    }
};

void tampilSarana(Include s){
    string nama[7] = {"AC", "WiFi", "WC Dalam", "Kasur", "Water Heater", "Lemari", "Meja"};
    bool nilai[7] = {s.ac, s.wifi, s.WC, s.kasur, s.waterHeater, s.lemari, s.meja}; // 1 untuk true dan 0 untuk false
    cout << "Fasilitas: ";
    for (int i = 0; i < 7; i++){
        if (nilai[i]) {
            cout << ", " << nama[i];
        }
    }
    cout<<endl;
}

void tampilSemuaKos(List_kos L){
    adr_kos P;
    adr_kamar Q;
    
    P = L.first;
    while(P!=nullptr){
        cout << "_________________________________" << endl;
        cout << "Nama Kos: " << P->info.nama << endl;
        cout << "Lokasi: " << P->info.lokasi << endl;
        cout << "Kategori: " << P->info.kategori << endl;
        cout << "Kontak: " << P->info.kontak << endl;
        cout << "Jumlah Kamar: " << P->info.jml_kamar << endl;
        tampilSarana(P->info.sarana);
        
        Q = P->down;
        while(Q!=nullptr){
            cout << "\nNomor Kamar: " << Q->info.nomor << endl;
            cout << "Terisi: " << (Q->info.terisi ? "Ya" : "Tidak") << endl;
            cout << "Harga: " << Q->info.harga << endl;
            if(Q->penghuni != nullptr){
                cout << "Nama Penghuni: " << Q->penghuni->info.nama << endl;
                cout << "Pembayaran: " << Q->penghuni->info.pembayaran << endl;
                cout << "Listrik: " << Q->penghuni->info.listrik << endl;
                if(Q->penghuni->info.statusBayar == false){
                    cout << "Status Bayar: Belum Bayar" << endl;
                }else{
                    cout << "Status Bayar: Sudah Bayar" << endl;
                }
            }
            Q = Q->next;
        }
        cout << endl;
        P = P->next;
    }
    cout << "_________________________________" << endl;
};


void tampilListKos(List_kos L){ // menampilkan semua kos yang ada di list
    adr_kos P;
    P = L.first;
    while(P!=nullptr){
        cout<<"Nama Kos: "<<P->info.nama<<endl;
        cout<<"Lokasi: "<<P->info.lokasi<<endl;
        cout<<"Kategori: "<<P->info.kategori<<endl;
        cout<<"Kontak: " <<P->info.kontak<<endl;
        cout<<"Jumlah Kamar: "<< P->info.jml_kamar<<endl;
        cout<<"Sarana: "; tampilSarana(P->info.sarana); cout << endl;
        P = P->next;
    }
};

void tampilListPenghuni(List_penghuni L){
    adr_penghuni P;
    P = L.first;
    while(P!=nullptr){
        cout << "_________________________________" << endl;
        cout << "Nama Penghuni: " << P->info.nama << endl;
        cout << "Komplain: " << (P->info.komplain == "" ? "-" : P->info.komplain) << endl;
        cout << "Pembayaran: " << P->info.pembayaran << endl;
        cout << "Listrik: " << P->info.listrik << endl;
        cout << "Status Bayar: " << (P->info.statusBayar ? "Sudah Bayar" : "Belum Bayar") << endl;
        P = P->next;
    }
    cout << "_________________________________" << endl;
};

void tampilAnggotaKos(adr_kos K){ // menampilkan semua penghuni yang ada di kos tertentu
    adr_kamar p;
    
    if(K!=nullptr){
        p=K->down;
        while(p!=nullptr){
            if(p->penghuni !=nullptr){
                cout<<"Nama Penghuni: "<<p->penghuni->info.nama<<endl;
                cout<<"Komplain: "<<p->penghuni->info.komplain<<endl;
                cout<<"Pembayaran kos: "<<p->penghuni->info.pembayaran<<endl;
                cout<<"Pembayaran Listrik: "<<p->penghuni->info.listrik<<endl;
                if(p->penghuni->info.statusBayar == false){
                    cout<<"Status Bayar: Belum Bayar"<<endl;    
                }else{
                    cout<<"Status Bayar: Sudah Bayar"<<endl;
                }
            }else{
                cout<<"Kamar "<<p->info.nomor<<" kosong."<<endl;
            }
            p=p->next;
        }
    }else{
        cout<<"Kos tidak terdapat penghuni."<<endl;
    } 
    
};
/*bool isLewat(elmTanggal t1, elmTanggal t2){

};                       // t1 setelah t2?
/*int  selisihBulan(elmTanggal t1, elmTanggal t2){

};
elmTanggal getTanggalSekarang(){
    
};                           
// kalau pakai <ctime>*/
