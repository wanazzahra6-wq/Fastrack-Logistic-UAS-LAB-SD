#include "riwayatTransaksi.h"

int RiwayatPengiriman::hash1(int key){
    return key % RIWAYAT_SIZE;
}

int RiwayatPengiriman::hash2(int key){
    return 19-(key % RIWAYAT_SIZE);
}

RiwayatPengiriman::RiwayatPengiriman(){
    table.resize(RIWAYAT_SIZE);
    status.resize(RIWAYAT_SIZE,0);
}

void RiwayatPengiriman::insert(Transaksi trx){
    int key = stoi(trx.idTransaksi.substr(4));
    int index = hash1(key);
    int step = hash2(key);
    int initialindex = index;

    while(true){
        if(status[index]==1 && table[index].first==key){
            table[index].second=trx;
            return;
        }

        if(status[index]==0){
            table[index]= make_pair(key, trx);
            status[index]=1;
            return;
        }

        index = (index + step) % RIWAYAT_SIZE;

        if(index == initialindex){
            break;
        }
    }

    cout << "Tabel penuh" << endl;
}

void RiwayatPengiriman::search(string id){
    int key = stoi(id.substr(4));
    int index = hash1(key);
    int step = hash2(key);
    int initialindex = index;

    while(status[index]!=0){
        if(status[index]==1 && table[index].first==key){
            cout << "ID Transaksi: " << table[index].second.idTransaksi << endl;
            cout << "Tujuan Cabang: " << table[index].second.tujuanCabang << endl;
            cout << "Jarak: " << table[index].second.jarakKm << " km" << endl;
            cout << "Total Biaya Barang: " << table[index].second.totalBiayaBarang << endl;
            cout << "Ongkos Kirim: " << table[index].second.ongkosKirim << endl;
            cout << "Total Keseluruhan: " << table[index].second.totalKeseluruhan << endl;

            cout << "\nDaftar Paket:\n";

            for (int i = 0; i < table[index].second.daftarPaket.size(); i++) {
                cout << "ID Paket: " << table[index].second.daftarPaket[i].first << endl;
                cout << "Nama Barang: " << table[index].second.daftarPaket[i].second.nama << endl;
            }
            cout << endl;
            return;
        }

        index = (index + step) % RIWAYAT_SIZE;

        if(index == initialindex){
            break;
        }
    }

    cout << "Data tidak ditemukan" << endl;
}