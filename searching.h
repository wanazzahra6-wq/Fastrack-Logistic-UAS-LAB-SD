#ifndef PENCARIAN_H
#define PENCARIAN_H

#include "tabelPaket.h"   
#include <vector>
#include <utility>

vector<pair<int, barang>> linearSearchNama(const vector<pair<int, barang>>& daftarPaket, string kataKunci);

vector<pair<int, barang>> linearSearchKategori(const vector<pair<int, barang>>& daftarPaket, string kategoriDicari);

vector<pair<int, barang>> binarySearchRentangBiaya(vector<pair<int, barang>> daftarPaket, int biayaMinimum, int biayaMaksimum);

void menuPencarian(const vector<pair<int, barang>>& daftarPaket);

#endif
