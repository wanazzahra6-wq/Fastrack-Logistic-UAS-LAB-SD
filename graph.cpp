#include "graph.h"

Graph::Graph(int banyakTitik) {
    numberVertex = banyakTitik;
    adjMatrix.resize(numberVertex, vector<int>(numberVertex, 0));
}

void Graph::addEdge(int i, int j, int bobot) {
    if (i >= 0 && i < numberVertex && j >= 0 && j < numberVertex) {
        adjMatrix[i][j] = bobot;
        adjMatrix[j][i] = bobot;
    } else {
        cout << "Index nonvalid" << endl;
    }
}

void Graph::printAdjMatrix() {
    for (int i = 0; i < numberVertex; i++) {
        for (int j = 0; j < numberVertex; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

void Graph::bfs(int startVertex) {
    vector<bool> visited(numberVertex, false);
    queue<int> titikVisit;

    visited[startVertex] = true;
    titikVisit.push(startVertex);

    cout << "Urutan BFS: ";
    while (!titikVisit.empty()) {
        int currentVertex = titikVisit.front();
        titikVisit.pop();
        cout << currentVertex << " ";

        for (int i = 0; i < numberVertex; i++) {
            if (adjMatrix[currentVertex][i] > 0 && !visited[i]) {
                visited[i] = true;
                titikVisit.push(i);
            }
        }
    }
    cout << endl;
}

void Graph::dfs(int startVertex) {
    vector<bool> visited(numberVertex, false);
    cout << "Urutan DFS: ";
    dfsRekursif(startVertex, visited);
    cout << endl;
}

void Graph::dfsRekursif(int currentVertex, vector<bool>& visited) {
    visited[currentVertex] = true;
    cout << currentVertex << " ";

    for (int i = 0; i < numberVertex; i++) {
        if (adjMatrix[currentVertex][i] > 0 && !visited[i]) {
            dfsRekursif(i, visited);
        }
    }
}

void Graph::dijkstra(int sumber) {
    jarak.assign(numberVertex, INT_MAX);
    prev.assign(numberVertex, -1);
    vector<bool> selesai(numberVertex, false);
    jarak[sumber] = 0;

    for (int k = 0; k < numberVertex; k++) {
        int u = -1;
        for (int i = 0; i < numberVertex; i++) {
            if (!selesai[i] && jarak[i] != INT_MAX && (u == -1 || jarak[i] < jarak[u]))
                u = i;
        }
        if (u == -1) break;
        selesai[u] = true;

        for (int v = 0; v < numberVertex; v++) {
            if (adjMatrix[u][v] > 0 && jarak[u] + adjMatrix[u][v] < jarak[v]) {
                jarak[v] = jarak[u] + adjMatrix[u][v];
                prev[v] = u;
            }
        }
    }
}

void Graph::cetakRuteRekursif(int tujuan) {
    if (prev[tujuan] != -1) {
        cetakRuteRekursif(prev[tujuan]);
        cout << " -> ";
    }
    cout << tujuan;
}

int Graph::hitungRute(int sumber, int tujuan) {
    if (sumber < 0 || sumber >= numberVertex || tujuan < 0 || tujuan >= numberVertex) {
        cout << "Lokasi tidak valid" << endl;
        return -1;
    }

    dijkstra(sumber);

    if (jarak[tujuan] == INT_MAX) {
        cout << "Tidak terhubung" << endl;
        return -1;
    }

    cout << "Rute        : ";
    cetakRuteRekursif(tujuan);
    cout << endl;
    cout << "Total jarak : " << jarak[tujuan] << " km" << endl;
    cout << "Ongkos kirim: Rp " << jarak[tujuan] * TARIF_PER_KM << endl;
    return jarak[tujuan];
}

void bangunJaringan(Graph& g) {
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 6);
    g.addEdge(0, 3, 5);
    g.addEdge(1, 4, 7);
    g.addEdge(1, 5, 3);
    g.addEdge(2, 3, 2);
    g.addEdge(2, 6, 8);
    g.addEdge(3, 5, 6);
    g.addEdge(3, 6, 4);
    g.addEdge(4, 7, 5);
    g.addEdge(4, 8, 9);
    g.addEdge(5, 7, 4);
    g.addEdge(5, 9, 10);
    g.addEdge(6, 9, 3);
    g.addEdge(7, 8, 2);
    g.addEdge(8, 9, 6);
}