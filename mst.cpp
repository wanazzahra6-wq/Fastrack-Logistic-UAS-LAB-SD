#include "mst.h"
#include <iostream>
#include <algorithm>
using namespace std;

GraphMST::GraphMST(int jumlahTitik) {
    this->jumlahTitik = jumlahTitik;
}

void GraphMST::tambahEdge(int asal, int tujuan, int jarak) {
    daftarEdge.push_back({asal, tujuan, jarak});
}

void GraphMST::kruskal() {

    sort(daftarEdge.begin(), daftarEdge.end(),
         [](Edge pertama, Edge kedua) {
             return pertama.jarak < kedua.jarak;
         });


    vector<int> induk(jumlahTitik);
    for (int i = 0; i < jumlahTitik; i++) {
        induk[i] = i;
    }

    int totalJarak = 0;
    int jumlahEdgeTerpilih = 0;

    cout << "Edge pada MST:" << endl;

    for (Edge edge : daftarEdge) {
        int indukAsal = edge.asal;
        int indukTujuan = edge.tujuan;

        while (induk[indukAsal] != indukAsal)
            indukAsal = induk[indukAsal];

        while (induk[indukTujuan] != indukTujuan)
            indukTujuan = induk[indukTujuan];


        if (indukAsal != indukTujuan) {
            cout << "Titik " << edge.asal << " - Titik " << edge.tujuan
                 << " : " << edge.jarak << " km" << endl;

            totalJarak += edge.jarak;
            induk[indukAsal] = indukTujuan;   
            jumlahEdgeTerpilih++;

            if (jumlahEdgeTerpilih == jumlahTitik - 1)
                break;
        }
    }

    if (jumlahEdgeTerpilih == jumlahTitik - 1) {
        const int tarifPerKilometer = 4000;
        cout << "Total jarak       : " << totalJarak << " km" << endl;
        cout << "Biaya operasional : Rp " << totalJarak * tarifPerKilometer << endl;
    } else {
        cout << "Graf tidak terhubung!" << endl;
    }
}

void menuPohonMerentangMinimum() {
    cout << "\n=== Jalur Distribusi Utama (Minimum Spanning Tree) ===" << endl;

    GraphMST graph(10);   

    graph.tambahEdge(0, 1, 4);
    graph.tambahEdge(0, 2, 6);
    graph.tambahEdge(0, 3, 5);
    graph.tambahEdge(1, 4, 7);
    graph.tambahEdge(1, 5, 3);
    graph.tambahEdge(2, 3, 2);
    graph.tambahEdge(2, 6, 8);
    graph.tambahEdge(3, 5, 6);
    graph.tambahEdge(3, 6, 4);
    graph.tambahEdge(4, 7, 5);
    graph.tambahEdge(4, 8, 9);
    graph.tambahEdge(5, 7, 4);
    graph.tambahEdge(5, 9, 10);
    graph.tambahEdge(6, 9, 3);
    graph.tambahEdge(7, 8, 2);
    graph.tambahEdge(8, 9, 6);

    graph.kruskal();
}