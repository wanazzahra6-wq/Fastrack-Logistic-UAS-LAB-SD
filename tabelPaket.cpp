#include "tabelPaket.h"

int HashTable::hash1(int key){
    return key % TABLE_SIZE;
}

int HashTable::hash2(int key){
    return 19 - (key % TABLE_SIZE);
}

HashTable::HashTable(){
    table.resize(TABLE_SIZE);
    status.resize(TABLE_SIZE, 0);
}

void HashTable::insert(int key, barang value){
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

void HashTable::search(int key){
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

        if(index==initialindex){
            break;
        }
    }

    cout << "Data tidak ditemukan" << endl;
}