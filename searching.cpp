#include "searching.h"
#include <iostream>
#include <iomanip>
using namespace std;

string hurufKecil(string teks) {
    for (int i = 0; i < teks.size(); i++) {
        teks[i] = tolower(teks[i]);
    }
    return teks;
}

vector<pair<int, barang>> linearSearchNama(const vector<pair<int, barang>>& daftarPaket, string kataKunci) {
    vector<pair<int, barang>> hasil;
    kataKunci = hurufKecil(kataKunci);

    for (int i = 0; i < daftarPaket.size(); i++) {
        string namaBarang = hurufKecil(daftarPaket[i].second.nama);
        if (namaBarang.find(kataKunci) != string::npos) { 
            hasil.push_back(daftarPaket[i]);
        }
    }
    return hasil;
}

vector<pair<int, barang>> linearSearchKategori(const vector<pair<int, barang>>& daftarPaket, string kategoriDicari) {
    vector<pair<int, barang>> hasil;
    kategoriDicari = hurufKecil(kategoriDicari);

    for (int i = 0; i < daftarPaket.size(); i++) {
        if (hurufKecil(daftarPaket[i].second.kategori) == kategoriDicari) {
            hasil.push_back(daftarPaket[i]);
        }
    }
    return hasil;
}

void urutkanBerdasarkanBiaya(vector<pair<int, barang>>& daftarPaket) {
    int n = daftarPaket.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (daftarPaket[j].second.harga > daftarPaket[j + 1].second.harga) {
                pair<int, barang> temp = daftarPaket[j];
                daftarPaket[j] = daftarPaket[j + 1];
                daftarPaket[j + 1] = temp;
            }
        }
    }
}

int cariIndeksAwal(const vector<pair<int, barang>>& daftarPaket, int target) {
    int kiri = 0, kanan = daftarPaket.size() - 1;
    int hasil = daftarPaket.size();         

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;

        if (daftarPaket[tengah].second.harga >= target) {
            hasil = tengah;             
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }
    return hasil;
}

vector<pair<int, barang>> binarySearchRentangBiaya(vector<pair<int, barang>> daftarPaket, int biayaMinimum, int biayaMaksimum) {
    vector<pair<int, barang>> hasil;

    urutkanBerdasarkanBiaya(daftarPaket);                    
    int indeksAwal = cariIndeksAwal(daftarPaket, biayaMinimum);   

    for (int i = indeksAwal; i < daftarPaket.size(); i++) {
        if (daftarPaket[i].second.harga > biayaMaksimum) break;
        hasil.push_back(daftarPaket[i]);
    }
    return hasil;
}

void tampilkanHasil(const vector<pair<int, barang>>& hasil) {
    if (hasil.empty()) {
        cout << "Paket tidak ditemukan." << endl;
        return;
    }
    cout << left << setw(6) << "ID" << setw(30) << "Nama Barang"
         << setw(14) << "Kategori" << "Biaya Dasar (Rp)" << endl;
    for (int i = 0; i < hasil.size(); i++) {
        cout << left << setw(6) << hasil[i].first
             << setw(30) << hasil[i].second.nama
             << setw(14) << hasil[i].second.kategori
             << hasil[i].second.harga << endl;
    }
    cout << "Ditemukan " << hasil.size() << " paket." << endl;
}

void menuPencarian(const vector<pair<int, barang>>& daftarPaket) {
    int pilihan;
    cout << "\n=== Pencarian Paket ===" << endl;
    cout << "1. Berdasarkan nama barang (Linear Search)" << endl;
    cout << "2. Berdasarkan kategori (Linear Search)" << endl;
    cout << "3. Berdasarkan rentang biaya (Binary Search)" << endl;
    cout << "Pilih: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string kataKunci;
        cout << "Masukkan nama barang: ";
        getline(cin, kataKunci);
        tampilkanHasil(linearSearchNama(daftarPaket, kataKunci));
    } else if (pilihan == 2) {
        string kategori;
        cout << "Masukkan kategori (Elektronik/Dokumen/Pakaian/Makanan): ";
        getline(cin, kategori);
        tampilkanHasil(linearSearchKategori(daftarPaket, kategori));
    } else if (pilihan == 3) {
        int biayaMinimum, biayaMaksimum;
        cout << "Biaya minimum: ";
        cin >> biayaMinimum;
        cout << "Biaya maksimum: ";
        cin >> biayaMaksimum;
        tampilkanHasil(binarySearchRentangBiaya(daftarPaket, biayaMinimum, biayaMaksimum));
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}
