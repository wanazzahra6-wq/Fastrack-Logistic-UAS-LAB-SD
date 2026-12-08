#include "graph.h"

int main() {
    Graph g(10);
    bangunJaringan(g);

    g.bfs(0);
    g.dfs(0);

    int tujuan;
    while (true) {
    cout << "Masukkan kota tujuan (0-9, -1 untuk keluar): ";
    cin >> tujuan;
    if (tujuan == -1) break;
    g.hitungRute(0, tujuan);
    cout << endl;
    }

    return 0;
}