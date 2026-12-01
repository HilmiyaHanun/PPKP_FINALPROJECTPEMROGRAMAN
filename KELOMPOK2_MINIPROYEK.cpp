#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <tuple>
#include <utility>
using namespace std;

struct Buku {
  string judul;
  string penulis;
  string id;
  int tahun;
};
struct Huruf {
  unsigned char huruf;
  size_t skip;
  bool sudah_diisi;
};

vector<Buku> dataBuku = {
// ID buku (kode kategori)(tahun terbit)(2 angka random)
    // fiksi (010)
    {"Laskar Pelangi", "Andrea Hirata", "010/200583", 2005},
    {"Bumi", "Tere Liye", "010/201462", 2014},
    {"Laut Bercerita", "Leila S. Chudori", "010/201795", 2017},
    {"Harry Potter and the Philosopher's Stone", "J.K. Rowling", "010/199745", 1997},
    {"Harry Potter and the Chamber of Secrets", "J.K. Rowling", "010/199834", 1998},
    {"Harry Potter and the Prisoner of Azkaban", "J.K. Rowling", "010/199976", 1999},
    {"Harry Potter and the Goblet of Fire", "J.K. Rowling", "010/200031", 2000},
    {"Harry Potter and the Order of the Phoenix", "J.K. Rowling", "010/200367", 2003},
    {"Harry Potter and the Half-Blood Prince", "J.K. Rowling", "010/200518", 2005},
    {"Harry Potter and the Deathly Hallows", "J.K. Rowling", "010/200729", 2007},
    {"The Little Prince", "Antoine de Saint-Exupery", "010/194354", 1943},

    // nonfiksi (020)
    {"Filosofi Teras", "Henry Manampiring", "020/201846", 2018},
    {"Atomic Habits", "James Clear", "020/201837", 2018},
    {"Sapiens", "Yuval Noah Harari", "020/201159", 2011},
    {"The Psychology of Money", "Morgan Housel", "020/202074", 2020},

    // sains (030)
    {"A Brief History of Time", "Stephen Hawking", "030/198826", 1988},
    {"Cosmos", "Carl Sagan", "030/198043", 1980},
    {"The Selfish Gene", "Richard Dawkins", "030/197612", 1976},
    {"Astrophysics for People in a Hurry", "Neil deGrasse Tyson", "030/201791", 2017},

    // sosial (040)
    {"Sosiologi Suatu Pengantar", "Soerjono Soekanto", "040/198237", 1982},
    {"Pengantar Ilmu Politik", "Miriam Budiardjo", "040/197258", 1972},
    {"Orientalism", "Edward Said", "040/197891", 1978},

    // referensi (050)
    {"Kamus Besar Bahasa Indonesia", "Badan Pengembangan dan Pembinaan Bahasa", "050/201634", 2016},
    {"Kamus Inggris-Indonesia", "John M. Echols dan Hassan Shadily", "050/197568", 1975},
    {"Guinness World Records", "Guinness World Records", "050/195527", 1955}

};
/// harus jadi unsigned char
/// (https://en.cppreference.com/cpp/string/byte/tolower)
tuple<size_t, unsigned char> genHash(const vector<Huruf> &dataHuruf,
                                     unsigned char huruf_in) {
  size_t j = 0;
  unsigned char huruf = std::tolower(huruf_in);
  size_t hash = ((size_t)huruf + j) % dataHuruf.size();
  while (dataHuruf[hash].sudah_diisi && dataHuruf[hash].huruf != huruf) {
    j++;
    hash = ((size_t)huruf + j) % dataHuruf.size();
  }
  return {hash, huruf};
};

vector<Buku> search(string kataKunci) {

  if (kataKunci.length() > 0) {

    //  bangun  tabel huruf
    vector<Huruf> dataHuruf(max(kataKunci.length(), (size_t)256));
    size_t i;

    for (i = 0; i < kataKunci.length() - 1; i++) {

      auto [hash, huruf] = genHash(dataHuruf, kataKunci[i]);
      size_t skip = kataKunci.length() - i - 1;
      dataHuruf[hash] = {huruf, skip, true};
    }
  
    // harus jadi unsigned char
    // (https://en.cppreference.com/cpp/string/byte/tolower)
    auto [hash, huruf] = genHash(dataHuruf, kataKunci[i]);
    if (!dataHuruf[hash].sudah_diisi) {
      dataHuruf[hash] = {huruf, kataKunci.length(), true};
    }

    vector<Buku> hasilSearch;
    for (size_t i = 0; i < dataBuku.size(); i++) {
      string teks = dataBuku[i].judul + " " + dataBuku[i].penulis + " " +
                    std::to_string(dataBuku[i].tahun);
      if (kataKunci.length() > teks.length()) {
        continue;
      }
      for (size_t j = 0; j <= teks.length() - kataKunci.length(); j += 1) {
        struct SizeTAtauKosong {
          size_t _;
          bool kosong;
        };
        bool k_terinterupsi = false;
        for (SizeTAtauKosong k = {kataKunci.length() - 1, false}; !k.kosong;
             k._ == 0 ? (k.kosong = true) : k._--) {

          if (std::tolower(static_cast<unsigned char>(teks[j + k._])) !=

              std::tolower(static_cast<unsigned char>(kataKunci[k._]))) {

            auto [hash, huruf] =
                genHash(dataHuruf, teks[j + kataKunci.length() - 1]);
            if (dataHuruf[hash].sudah_diisi && dataHuruf[hash].huruf == huruf) {
              j += dataHuruf[hash].skip - 1;
            } else {
              j += kataKunci.length() - 1;
            }

            k_terinterupsi = true;
            break;
          }
        }
        if (!k_terinterupsi) {
          hasilSearch.push_back(dataBuku[i]);

          break;
        }
      }
    }
    return hasilSearch;
  } else {
    return dataBuku;
  }
}

void sort_and_display(vector<Buku> arrayOutput);
void searchMenu() {
  string kataKunci;
  cout << "Masukkan kata kunci yang ingin dicari. Kata kunci dapat dari judul, "
          "tahun terbit, dan nama penulis."
       << endl;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  getline(cin, kataKunci);
  vector<Buku> list = search(kataKunci);
  sort_and_display(list);
}

//sort

static string kecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); ++i) {
    hasil[i] = (char)tolower((unsigned char)hasil[i]);
    }
    return hasil;
}

static string kunciTeks(const Buku& b) {
    return kecil(b.judul + " " + b.penulis);
}

static bool harusSebelum(const Buku& a, const Buku& b, bool az) {
    string kunciA = kunciTeks(a);
    string kunciB = kunciTeks(b);
    if (az) {
        return kunciA < kunciB;
    } else {
        return kunciA > kunciB;
    }
}

void quickSort(vector<Buku>& data, int first, int last, bool az) {
    int i = first;
    int j = last;
    Buku pivot = data[(first + last) / 2];

    while (i <= j) {
        while (harusSebelum(data[i], pivot, az)) {
            i++;
        }
        while (harusSebelum(pivot, data[j], az)) {
            j--;
        }
        if (i <= j) {
            swap(data[i], data[j]);
            i++;
            j--;
        }
    }

    if (first < j) quickSort(data, first, j, az);
    if (i < last) quickSort(data, i, last, az);
}

void sortingOutput(vector<Buku>& arrayOutput) {
    if (arrayOutput.empty()) return;

    int pilihan = -1;
    while (pilihan != 0 && pilihan != 1) {
        cout << "Pilih urutan: 0 = Ascending (A-Z), 1 = Descending (Z-A): ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
        }
    }

    quickSort(arrayOutput, 0, (int)arrayOutput.size() - 1, pilihan == 0);
}

void sort_and_display(vector<Buku> arrayOutput) {
    if (arrayOutput.empty()) {
        cout << "Tidak ada buku yang ditemukan.\n";
        return;
    }

    sortingOutput(arrayOutput);

    for (size_t i = 0; i < arrayOutput.size(); i++) {
        cout << "Judul: " << arrayOutput[i].judul << endl;
        cout << "Penulis: " << arrayOutput[i].penulis << endl;
        cout << "Tahun Terbit: " << arrayOutput[i].tahun << endl;
        cout << "ID: " << arrayOutput[i].id << endl;
        cout << "---------------------------" << endl;
    }
}

//CARI ID
const int UKURAN_TABEL = 53;     // bilangan prima > jumlah buku
int tabelHash[UKURAN_TABEL];     // isi: indeks di dataBuku, -1 = kosong

int hitungHash(const string& id) {
    int hash = 0;
    for (size_t i = 0; i < id.length(); i++) {
        hash = (hash * 31 + (unsigned char)id[i]) % UKURAN_TABEL;
    }
    return hash;
}

// Mengisi tabel hash dari dataBuku (dipanggil sekali di awal program)
void bangunTabelHash() {
    for (int i = 0; i < UKURAN_TABEL; i++) {
        tabelHash[i] = -1;
    }
    for (size_t i = 0; i < dataBuku.size(); i++) {
        int pos = hitungHash(dataBuku[i].id);
        // linear probing: cari slot kosong berikutnya jika bertabrakan
        while (tabelHash[pos] != -1) {
            pos = (pos + 1) % UKURAN_TABEL;
        }
        tabelHash[pos] = (int)i;
    }
}

void cariId(){
    string id;
    cout << "Masukkan ID dari buku yang ingin Anda akses: ";
    cin >> id;

    int col = 0;
    int loc = hitungHash(id);
    while ((tabelHash[loc] != -1) && (dataBuku[tabelHash[loc]].id != id) && (col < UKURAN_TABEL)){
        col++;
        loc = (loc + 1) % UKURAN_TABEL;
    }

    if (tabelHash[loc] == -1 || col >= UKURAN_TABEL){
        cout << "Tidak bisa menemukan buku dengan ID tersebut" << endl;
    } else {
        Buku *buku = &dataBuku[tabelHash[loc]];
        cout << "====================================" << endl;
        cout << "Judul: " << buku->judul << endl;
        cout << "Penulis: " << buku->penulis << endl;
        cout << "Tahun: " << buku->tahun << endl;
        cout << "ID: " << buku->id << endl; 
        cout << "====================================" << endl;
    }


}

int main() {
    int choice = -1;
	bangunTabelHash();
    do {
        cout << "\n====================================\n";
        cout << "   PENCARIAN KOLEKSI PERPUSTAKAAN\n";
        cout << "====================================\n";
        cout << "1. Cari ID\n";
        cout << "2. Cari Judul/Penulis\n";
        cout << "3. List Semua Buku\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";
        cout << "Masukkan menu yang ingin Anda akses: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pilihan tidak valid!\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                cariId();
                break;

            case 2:
                searchMenu();
                break;

            case 3:
                sort_and_display(dataBuku); 
                break;
            case 0:
                cout << "Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak valid. Silahkan coba lagi!\n";
        }

    } while (choice != 0);

    return 0;
}