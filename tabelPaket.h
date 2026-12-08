#ifndef TABELPAKET_H
#define TABELPAKET_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int TABLE_SIZE = 20;

struct barang{
    string nama;
    string kategori;
    int harga;
};

class HashTable{
    private:
        vector<pair<int,barang>>table;
        vector<int>status;

        int hash1(int key);
        int hash2(int key);

    public:
        HashTable();
        void insert(int key, barang value);
        barang search(int key, bool ditemukan);
};

void isi(HashTable& ht);
#endif