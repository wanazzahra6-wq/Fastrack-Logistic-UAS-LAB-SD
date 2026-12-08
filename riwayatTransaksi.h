#ifndef RIWAYAT_H
#define RIWAYAT_H

#include <iostream>
#include <vector>
#include <string>
#include "manifest.h"

using namespace std;

const int RIWAYAT_SIZE = 20;
class RiwayatPengiriman{
    private:
    vector<pair<int,Transaksi>> table;
    vector<int> status;

    int hash1(int key);
    int hash2(int key);

    public:
    RiwayatPengiriman();
    void insert(Transaksi trx);
    void search(string id);
};


#endif