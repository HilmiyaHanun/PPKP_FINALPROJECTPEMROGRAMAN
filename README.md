
# Program Pencarian Koleksi Perpustakaan

## Deskripsi
Program Pencarian Koleksi Perpustakaan merupakan aplikasi berbasis bahasa C++ yang digunakan untuk mencari dan menampilkan informasi buku berdasarkan ID, judul, maupun nama penulis. Program ini dibuat untuk mempermudah proses pencarian koleksi buku dengan menerapkan beberapa konsep struktur data dan algoritma, seperti Hash Table, String Matching, dan Sorting.

## Fitur Utama

### 1. Pencarian Berdasarkan ID
- Mencari buku menggunakan ID unik.
- Menggunakan algoritma Hashing.
- Menggunakan metode Linear Probing untuk menangani collision.
- Menampilkan informasi buku jika ID ditemukan.
- Menampilkan jumlah collision saat proses pencarian.

### 2. Pencarian Berdasarkan Judul dan Penulis
- Mencari buku menggunakan kata kunci.
- Pencarian dapat dilakukan berdasarkan judul, nama penulis, maupun tahun terbit.
- Pencarian tidak membedakan huruf besar dan kecil (case-insensitive).
- Menggunakan algoritma String Matching dengan pendekatan Hashing untuk menentukan pergeseran pencarian.

### 3. Pengurutan Data Buku
- Mengurutkan hasil pencarian maupun seluruh koleksi buku.
- Menyediakan dua pilihan pengurutan:
  - Ascending (A-Z)
  - Descending (Z-A)
- Menggunakan algoritma Quick Sort.
- Pengurutan berdasarkan gabungan judul dan nama penulis.

### 4. Daftar Seluruh Buku
- Menampilkan seluruh koleksi buku yang tersedia.
- Informasi yang ditampilkan meliputi:
  - Judul buku
  - Nama penulis
  - Tahun terbit
  - ID buku

## Kategori Buku

Koleksi buku dalam program dibagi menjadi lima kategori:

| Kategori | Kode |
|---|---|
| Fiksi | 010 |
| Nonfiksi | 020 |
| Sains | 030 |
| Sosial | 040 |
| Referensi | 050 |

## Format ID Buku

ID buku terdiri dari tiga bagian:

`Kode Kategori + Tahun Terbit + 2 Digit Tambahan`

Contoh:
`010200583`

Keterangan:
- `010` = Kategori fiksi
- `2005` = Tahun terbit
- `83` = Dua digit tambahan

## Teknologi dan Algoritma

| Komponen | Implementasi |
|---|---|
| Bahasa Pemrograman | C++ |
| Struktur Data | Vector, Struct, Hash Table |
| Pencarian ID | Hashing |
| Penanganan Collision | Linear Probing |
| Pencarian Kata Kunci | String Matching |
| Pengurutan | Quick Sort |

## Tampilan Menu

Ketika program dijalankan, pengguna akan menemukan menu berikut:

```text
====================================
   PENCARIAN KOLEKSI PERPUSTAKAAN
====================================
1. Cari ID
2. Cari Judul/Penulis
3. List Semua Buku
0. Keluar
====================================
Enter your choice:
```

## Struktur Data Buku

Setiap buku direpresentasikan menggunakan struct `Buku` yang memiliki empat atribut:

```cpp
struct Buku {
    string judul;
    string penulis;
    string id;
    int tahun;
};
```

Data koleksi buku disimpan menggunakan `vector<Buku>`.

