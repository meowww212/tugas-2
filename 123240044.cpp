#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Mahasiswa {
    int id;
    string nama;
    string nim;
    string jurusan;
};

Mahasiswa data[100];  // maksimal 100 data mahasiswa
int jumlahData = 0;

// Fungsi
void simpanKeFile();
void muatDariFile();
void tambahData();
void tampilData();
void updateData();
void hapusData();

int main() {
    muatDariFile(); // load data dari file saat mulai

    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "   PROGRAM CRUD DATA MAHASISWA   \n";
        cout << "=================================\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Data\n";
        cout << "3. Ubah Data\n";
        cout << "4. Hapus Data\n";
        cout << "5. Keluar\n";
        cout << "---------------------------------\n";
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: tampilData(); break;
            case 3: updateData(); break;
            case 4: hapusData(); break;
            case 5:
                simpanKeFile();
                cout << "\nData disimpan. Keluar dari program...\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    return 0;
}

// Tambah data
void tambahData() {
    cout << "\n--- Tambah Data Mahasiswa ---\n";
    cout << "Masukkan ID       : ";
    cin >> data[jumlahData].id;
    cin.ignore();
    cout << "Masukkan Nama     : ";
    getline(cin, data[jumlahData].nama);
    cout << "Masukkan NIM      : ";
    getline(cin, data[jumlahData].nim);
    cout << "Masukkan Jurusan  : ";
    getline(cin, data[jumlahData].jurusan);

    jumlahData++;
    simpanKeFile();
    cout << "Data berhasil ditambahkan!\n";
}

// Tampilkan data
void tampilData() {
    cout << "\n--- Daftar Data Mahasiswa ---\n";
    if (jumlahData == 0) {
        cout << "Belum ada data tersimpan.\n";
        return;
    }

    cout << left << setw(5) << "ID"
         << setw(20) << "Nama"
         << setw(15) << "NIM"
         << setw(15) << "Jurusan" << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < jumlahData; i++) {
        cout << left << setw(5) << data[i].id
             << setw(20) << data[i].nama
             << setw(15) << data[i].nim
             << setw(15) << data[i].jurusan << endl;
    }
}

// Update data
void updateData() {
    int cari;
    cout << "\nMasukkan ID yang akan diubah: ";
    cin >> cari;
    cin.ignore();

    bool ditemukan = false;
    for (int i = 0; i < jumlahData; i++) {
        if (data[i].id == cari) {
            cout << "Data ditemukan. Masukkan data baru.\n";
            cout << "Nama baru     : ";
            getline(cin, data[i].nama);
            cout << "NIM baru      : ";
            getline(cin, data[i].nim);
            cout << "Jurusan baru  : ";
            getline(cin, data[i].jurusan);

            simpanKeFile();
            cout << "Data berhasil diperbarui!\n";
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan)
        cout << "Data dengan ID tersebut tidak ditemukan!\n";
}

// Hapus data
void hapusData() {
    int cari;
    cout << "\nMasukkan ID yang akan dihapus: ";
    cin >> cari;
    cin.ignore();

    bool ditemukan = false;
    for (int i = 0; i < jumlahData; i++) {
        if (data[i].id == cari) {
            // geser data ke kiri
            for (int j = i; j < jumlahData - 1; j++) {
                data[j] = data[j + 1];
            }
            jumlahData--;
            simpanKeFile();
            cout << "Data berhasil dihapus!\n";
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan)
        cout << "Data dengan ID tersebut tidak ditemukan!\n";
}

// Simpan data ke file
void simpanKeFile() {
    ofstream file("data_mahasiswa.txt");
    for (int i = 0; i < jumlahData; i++) {
        file << data[i].id << " "
             << data[i].nama << " "
             << data[i].nim << " "
             << data[i].jurusan << endl;
    }
    file.close();
}

// Muat data dari file
void muatDariFile() {
    ifstream file("data_mahasiswa.txt");
    if (!file.is_open()) return;

    jumlahData = 0;
    while (file >> data[jumlahData].id
                >> data[jumlahData].nama
                >> data[jumlahData].nim
                >> data[jumlahData].jurusan) {
        jumlahData++;
    }
    file.close();
}
