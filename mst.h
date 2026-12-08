#ifndef MST_H
#define MST_H

#include <vector>
using namespace std;

struct Edge {
    int asal, tujuan, jarak;
};

class GraphMST {
private:
    int jumlahTitik;
    vector<Edge> daftarEdge;

public:
    GraphMST(int jumlahTitik);
    void tambahEdge(int asal, int tujuan, int jarak);
    void kruskal();
};

void menuPohonMerentangMinimum();

#endif
