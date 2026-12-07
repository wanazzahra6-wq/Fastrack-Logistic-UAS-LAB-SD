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

        int hash1(int key){
            return key % TABLE_SIZE;
        }

        int hash2(int key){
            return 19 - (key % TABLE_SIZE);
        }

    public:
        HashTable(){
            table.resize(TABLE_SIZE);
            status.resize(TABLE_SIZE, 0);
        }

        void insert(int key, barang value){
            int index=hash1(key);
            int step=hash2(key);
            int initialindex = index;

            while(true){
                if(status[index]==1 && table[index].first == key){
                    table[index].second=value;
                    return;
                }

                if(status[index]==0){
                    table[index]= make_pair(key,value);
                    status[index]=1;
                    return;
                }

                index = (index + step)%TABLE_SIZE;

                if(index == initialindex){
                    break;
                }
            }
        }

        void search(int key){
            int index=hash1(key);
            int step = hash2(key);
            int initialindex=index;

            while(status[index]!=0){
                if(status[index]==1 && table[index].first == key){
                    cout << table[index].first << "\t" << table[index].second.nama
                    <<"\t" << table[index].second.kategori << "\t\t"
                    <<table[index].second.harga<<endl;
                    return;
                }

                index=(index + step)%TABLE_SIZE;

                if(index=initialindex){
                    break;
                }
            }

            cout << "Data tidak ditemukan" << endl;
        }
};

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