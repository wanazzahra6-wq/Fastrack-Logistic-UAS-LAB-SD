#include "tabelPaket.h"
#include <iostream>

using namespace std;

int main(){
    HashTable ht;
    barang daftarbarang[20]={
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

    int id=101;

    for(int i=0; i<TABLE_SIZE; i++){
        ht.insert(id,daftarbarang[i]);
        id++;
    }
}