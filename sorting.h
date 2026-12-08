#ifndef SORTING_H
#define SORTING_H

#include "tabelPaket.h"
#include <vector>
#include <utility>

std::vector<std::pair<int, barang>> buatListPaket(const barang daftarbarang[], int jumlah);

void mergeSortPaket(std::vector<std::pair<int, barang>>& arr, int left, int right, int mode);

void tampilkanTabelPaket(const std::vector<std::pair<int, barang>>& daftar);

#endif