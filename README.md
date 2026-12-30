# Pendataan anak kos

Program ini mengatur data rumah kos, kamar, dan penghuni menggunakan struktur data linked list.

## Struktur data

Program ini memakai dua linked list utama:

1. List kos: Menyimpan data rumah kos. Setiap node kos memiliki pointer down yang menunjuk ke list kamar.
2. List penghuni: Menyimpan data semua penghuni kos.

Setiap kamar dalam list kamar memiliki pointer ke penghuni jika kamar tersebut terisi.

## Alur kerja

1. Tambah data kos: Membuat node baru di list kos.
2. Tambah kamar: Menambahkan node kamar ke list down milik node kos tertentu.
3. Tambah penghuni: Membuat node penghuni di list penghuni.
4. Check-in: Menghubungkan pointer penghuni di node kamar dengan node penghuni yang dipilih, lalu menandai kamar sebagai terisi.
5. Check-out: Mengosongkan pointer penghuni di node kamar dan menandai kamar sebagai kosong.
6. Hapus data: Menghapus node kos atau penghuni dari list masing-masing dengan menjaga koneksi pointer prev dan next agar list tetap terhubung.

## Arsitektur / Model Linked List (MLL)

![](./DIAGRAM.jpeg)

Program menggunakan menu berbasis switch-case untuk mengelola operasi di atas.
