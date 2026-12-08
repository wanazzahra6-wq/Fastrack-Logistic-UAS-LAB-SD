#include "manifest.h"
#include "sorting.h"
#include <iostream>

using namespace std;

static int nomorUrutTransaksi = 1001;

void tambahKeManifest(vector<pair<int, barang>>& manifest, int idPaket, const barang& item) {
    for (const auto& m : manifest) {
        if (m.first == idPaket) {
            cout << "Paket ID " << idPaket << " sudah ada di dalam manifest!\n";
            return;
        }
    }

    manifest.push_back(make_pair(idPaket, item));
    cout << "Berhasil menambahkan '" << item.nama << "' (ID " << idPaket << ") ke manifest kurir.\n";
}

void hapusDariManifest(vector<pair<int, barang>>& manifest, int idPaket) {
    for (auto it = manifest.begin(); it != manifest.end(); ++it) {
        if (it->first == idPaket) {
            cout << "Paket '" << it->second.nama << "' (ID " << idPaket << ") dihapus dari manifest.\n";
            manifest.erase(it);
            return;
        }
    }
    cout << "Paket dengan ID " << idPaket << " tidak ditemukan di dalam manifest.\n";
}

void tampilkanManifest(const vector<pair<int, barang>>& manifest) {
    cout << "\n=== DAFTAR MUATAN KURIR (MANIFEST) ===" << endl;
    if (manifest.empty()) {
        cout << "Manifest kurir masih kosong.\n";
        return;
    }

    tampilkanTabelPaket(manifest);
    int subtotal = 0;
    for (const auto& m : manifest) {
        subtotal += m.second.harga;
    }
    cout << "Jumlah Paket   : " << manifest.size() << " paket" << endl;
    cout << "Subtotal Biaya : Rp " << subtotal << endl;
}

bool prosesPengiriman(vector<pair<int, barang>>& manifest, int tujuanCabang, int jarakKm, Transaksi& trxOut) {
    if (manifest.empty()) {
        cout << "Gagal memproses: Manifest kurir masih kosong!\n";
        return false;
    }
    if (jarakKm <= 0) {
        cout << "Gagal memproses: Cabang tujuan atau jarak tidak valid!\n";
        return false;
    }

    int totalBarang = 0;
    for (const auto& m : manifest) {
        totalBarang += m.second.harga;
    }

    int ongkir = jarakKm * 4000; // Tarif Rp 4.000/km

    trxOut.idTransaksi = "TRX-" + to_string(nomorUrutTransaksi++);
    trxOut.tujuanCabang = tujuanCabang;
    trxOut.daftarPaket = manifest;
    trxOut.totalBiayaBarang = totalBarang;
    trxOut.jarakKm = jarakKm;
    trxOut.ongkosKirim = ongkir;
    trxOut.totalKeseluruhan = totalBarang + ongkir;

    cout << "\n=== PENGIRIMAN BERHASIL DIPROSES ===" << endl;
    cout << "ID Transaksi     : " << trxOut.idTransaksi << endl;
    cout << "Cabang Tujuan    : Titik " << trxOut.tujuanCabang << " (" << trxOut.jarakKm << " km)" << endl;
    cout << "Total Biaya Paket: Rp " << trxOut.totalBiayaBarang << endl;
    cout << "Ongkos Kirim     : Rp " << trxOut.ongkosKirim << endl;
    cout << "Total Keseluruhan: Rp " << trxOut.totalKeseluruhan << endl;

    manifest.clear();
    return true;
}

int HashTransaksi::hashFunction(const string& idTrx) {
    int hash = 0;
    for (char c : idTrx) {
        hash = (hash * 31 + c) % SIZE;
    }
    return hash;
}

void HashTransaksi::simpanTransaksi(const Transaksi& trx) {
    int idx = hashFunction(trx.idTransaksi);
    table[idx].push_back(trx);
}

void HashTransaksi::cariTransaksi(const string& idTrx) {
    int idx = hashFunction(idTrx);
    for (const auto& trx : table[idx]) {
        if (trx.idTransaksi == idTrx) {
            cout << "\n=== DETAIL RIWAYAT TRANSAKSI ===" << endl;
            cout << "ID Transaksi     : " << trx.idTransaksi << endl;
            cout << "Cabang Tujuan    : Titik " << trx.tujuanCabang << " (" << trx.jarakKm << " km)" << endl;
            cout << "Total Biaya Paket: Rp " << trx.totalBiayaBarang << endl;
            cout << "Ongkos Kirim     : Rp " << trx.ongkosKirim << endl;
            cout << "Total Keseluruhan: Rp " << trx.totalKeseluruhan << endl;
            cout << "Daftar Paket yang Dikirim:";
            tampilkanTabelPaket(trx.daftarPaket);
            return;
        }
    }
    cout << "ID Transaksi '" << idTrx << "' tidak ditemukan.\n";
}