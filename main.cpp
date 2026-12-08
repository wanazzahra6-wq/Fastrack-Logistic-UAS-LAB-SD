#include <iostream>
#include <vector>
#include <string>
#include "tabelPaket.h"
#include "sorting.h"
#include "manifest.h"
#include "riwayatTransaksi.h"
#include "searching.h"
#include "graph.h"
#include "mst.h"

using namespace std;

int main() {
    HashTable ht;
    RiwayatPengiriman rp;

    isi(ht);

    barang daftarBarang[20] = {
        {"Laptop Kerja 14 Inch","Elektronik",45000},
        {"Monitor LED 24 Inch","Elektronik",65000},
        {"Keyboard Mechanical","Elektronik",25000},
        {"Powerbank 20.000 mAh","Elektronik",20000},
        {"Printer Inkjet","Elektronik",75000},
        {"Berkas Kontrak Kerja","Dokumen",15000},
        {"Ijazah & Transkrip","Dokumen",18000},
        {"Sertifikat Tanah","Dokumen",22000},
        {"Buku Katalog Produk","Dokumen",12000},
        {"Dokumen Pajak Tahunan","Dokumen",16000},
        {"Jaket Denim Tebal","Pakaian",28000},
        {"Sepatu Lari Olahraga","Pakaian",32000},
        {"Kemeja Batik Lengan Panjang","Pakaian",18000},
        {"Tas Ransel Gunung","Pakaian",40000},
        {"Kaos Polos (1 Lusin)","Pakaian",35000},
        {"Kopi Biji Gayo 1 kg","Makanan",24000},
        {"Kue Kering Lebaran","Makanan",30000},
        {"Madu Hutan Murni","Makanan",26000},
        {"Keripik Pisang Coklat","Makanan",14000},
        {"Rendang Kemasan Vakum","Makanan",28000}
    };

    vector<pair<int, barang>> daftarPaket;
    for (int i = 0; i < 20; i++) {
        daftarPaket.push_back(make_pair(101 + i, daftarBarang[i]));
    }

    Graph jaringan(10);
    bangunJaringan(jaringan);

    vector<pair<int, barang>> manifestKurir;

    int pilihan;
    do {
        cout << "\n===== FastTrack Logistics =====" << endl;
        cout << "1. Urutkan daftar paket" << endl;
        cout << "2. Cari paket berdasarkan ID" << endl;
        cout << "3. Cari paket berdasarkan nama/kategori/biaya" << endl;
        cout << "4. Manifest kurir & riwayat transaksi" << endl;
        cout << "5. Telusuri jaringan cabang" << endl;
        cout << "6. Rute terpendek & ongkos kirim" << endl;
        cout << "7. Jalur distribusi utama" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: {
                int modeSort;
                cout << "\n=== Urutkan Daftar Paket (Merge Sort) ===" << endl;
                cout << "1. Kategori (A - Z)" << endl;
                cout << "2. Biaya Termurah -> Termahal" << endl;
                cout << "3. Biaya Termahal -> Termurah" << endl;
                cout << "Pilih metode [1-3]: ";
                cin >> modeSort;

                if (modeSort >= 1 && modeSort <= 3) {
                    vector<pair<int, barang>> hasilSort = daftarPaket;
                    mergeSortPaket(hasilSort, 0, hasilSort.size() - 1, modeSort);
                    tampilkanTabelPaket(hasilSort);
                } else {
                    cout << "Pilihan pengurutan tidak valid." << endl;
                }
                break;
            }

            case 2: {
                int id;
                cout << "Masukkan ID paket: ";
                cin >> id;
                barang hasil = ht.search(id, false);
                if (hasil.nama != "") {
                    cout << "\n=== Paket Ditemukan ===" << endl;
                    cout << "ID Paket : " << id << endl;
                    cout << "Nama     : " << hasil.nama << endl;
                    cout << "Kategori : " << hasil.kategori << endl;
                    cout << "Biaya    : Rp " << hasil.harga << endl;
                } else {
                    cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
                }
                break;
            }

            case 3:
                menuPencarian(daftarPaket);
                break;

            case 4: {
                int subMenu;
                do {
                    cout << "\n=== Manifest Kurir & Riwayat Transaksi ===" << endl;
                    cout << "1. Tambah paket ke manifest" << endl;
                    cout << "2. Hapus paket dari manifest" << endl;
                    cout << "3. Lihat daftar muatan saat ini" << endl;
                    cout << "4. Proses pengiriman & buat transaksi" << endl;
                    cout << "5. Cari riwayat berdasarkan ID Transaksi" << endl;
                    cout << "0. Kembali ke menu utama" << endl;
                    cout << "Pilih [0-5]: ";
                    cin >> subMenu;

                    switch (subMenu) {
                        case 1: {
                            int idPaket;
                            cout << "Masukkan ID Paket (101 - 120): ";
                            cin >> idPaket;
                            barang itemDitemukan = ht.search(idPaket, false);
                            if (itemDitemukan.nama != "") {
                                tambahKeManifest(manifestKurir, idPaket, itemDitemukan);
                            }
                            break;
                        }
                        case 2: {
                            int idPaket;
                            cout << "Masukkan ID Paket yang akan dihapus: ";
                            cin >> idPaket;
                            hapusDariManifest(manifestKurir, idPaket);
                            break;
                        }
                        case 3:
                            tampilkanManifest(manifestKurir);
                            break;
                        case 4: {
                            int tujuan;
                            cout << "Masukkan Titik Cabang Tujuan (1 - 9): ";
                            cin >> tujuan;
                            int jarakKm = jaringan.hitungRute(0, tujuan);
                            Transaksi trxBaru;
                            if (prosesPengiriman(manifestKurir, tujuan, jarakKm, trxBaru)) {
                                rp.insert(trxBaru);
                            }
                            break;
                        }
                        case 5: {
                            string idTrx;
                            cout << "Masukkan ID Transaksi (contoh: TRX-1001): ";
                            cin >> idTrx;
                            rp.search(idTrx);
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Pilihan tidak valid." << endl;
                    }
                } while (subMenu != 0);
                break;
            }

            case 5:
                jaringan.bfs(0);
                jaringan.dfs(0);
                break;

            case 6: {
                int tujuan;
                cout << "Masukkan kota tujuan (0-9): ";
                cin >> tujuan;
                jaringan.hitungRute(0, tujuan);
                break;
            }

            case 7:
                menuPohonMerentangMinimum();
                break;

            case 0:
                cout << "Terima kasih." << endl;
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}