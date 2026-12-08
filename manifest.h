#ifndef MANIFEST_H
#define MANIFEST_H

#include "tabelPaket.h"
#include <vector>
#include <string>
#include <utility>

struct Transaksi {
    std::string idTransaksi;
    int tujuanCabang;
    std::vector<std::pair<int, barang>> daftarPaket;
    int totalBiayaBarang;
    int jarakKm;
    int ongkosKirim;
    int totalKeseluruhan;
};

void tambahKeManifest(std::vector<std::pair<int, barang>>& manifest, int idPaket, const barang& item);
void hapusDariManifest(std::vector<std::pair<int, barang>>& manifest, int idPaket);
void tampilkanManifest(const std::vector<std::pair<int, barang>>& manifest);
bool prosesPengiriman(std::vector<std::pair<int, barang>>& manifest, int tujuanCabang, int jarakKm, Transaksi& trxOut);

class HashTransaksi {
private:
    static const int SIZE = 20;
    std::vector<Transaksi> table[SIZE];
    int hashFunction(const std::string& idTrx);

public:
    void simpanTransaksi(const Transaksi& trx);
    void cariTransaksi(const std::string& idTrx);
};

#endif