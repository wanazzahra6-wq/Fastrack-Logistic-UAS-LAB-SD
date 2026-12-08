#include "sorting.h"
#include <iostream>
#include <iomanip>

using namespace std;

vector<pair<int, barang>> buatListPaket(const barang daftarbarang[], int jumlah) {
    vector<pair<int, barang>> listPaket;
    for (int i = 0; i < jumlah; i++) {
        listPaket.push_back(make_pair(101 + i, daftarbarang[i]));
    }
    return listPaket;
}

static void merge(vector<pair<int, barang>>& arr, int left, int mid, int right, int mode) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<pair<int, barang>> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        bool pilihKiri = false;

        if (mode == 1) {
            if (L[i].second.kategori != R[j].second.kategori) {
                pilihKiri = L[i].second.kategori < R[j].second.kategori;
            } else {
                pilihKiri = L[i].second.harga <= R[j].second.harga;
            }
        } else if (mode == 2) { // Urut Biaya Termurah -> Termahal
            pilihKiri = L[i].second.harga <= R[j].second.harga;
        } else if (mode == 3) { // Urut Biaya Termahal -> Termurah
            pilihKiri = L[i].second.harga >= R[j].second.harga;
        }

        if (pilihKiri) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortPaket(vector<pair<int, barang>>& arr, int left, int right, int mode) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortPaket(arr, left, mid, mode);
        mergeSortPaket(arr, mid + 1, right, mode);
        merge(arr, left, mid, right, mode);
    }
}

void tampilkanTabelPaket(const vector<pair<int, barang>>& daftar) {
    if (daftar.empty()) {
        cout << "Daftar paket kosong.\n";
        return;
    }

    cout << "\n" << left << setw(6) << "ID"
         << setw(30) << "Nama Barang"
         << setw(14) << "Kategori"
         << right << setw(16) << "Biaya Dasar (Rp)" << endl;
    cout << string(66, '-') << endl;

    for (const auto& item : daftar) {
        cout << left << setw(6) << item.first
             << setw(30) << item.second.nama
             << setw(14) << item.second.kategori
             << right << setw(16) << item.second.harga << endl;
    }
    cout << string(66, '-') << endl;
}