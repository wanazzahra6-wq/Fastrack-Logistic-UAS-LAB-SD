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
            case 1: /* Sorting (Merge Sort) */ break;
            case 2: {
                
                int id;
                cout << "Masukkan ID paket: ";
                cin >> id;
                barang hasil=ht.search(id,false);
                cout << id << "\t" << hasil.nama << "\t" 
                << hasil.kategori << "\t\t" << hasil.harga;
                break;
            }
            case 3: menuPencarian(daftarPaket); break;  
            case 4: /* Manifest & Riwayat (Array & Hash) */ break;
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
            case 7: menuPohonMerentangMinimum(); break;  
            case 0: cout << "Terima kasih." << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
