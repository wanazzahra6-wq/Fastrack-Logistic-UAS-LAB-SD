#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int TARIF_PER_KM = 4000;

class Graph {
    private:
        int numberVertex;
        vector<vector<int>> adjMatrix;
        vector<int> jarak;
        vector<int> prev;

        void dfsRekursif(int currentVertex, vector<bool>& visited);
        void cetakRuteRekursif(int tujuan);

    public:
        Graph(int banyakTitik);
        void addEdge(int i, int j, int bobot);
        void printAdjMatrix();
        void bfs(int startVertex);
        void dfs(int startVertex);
        void dijkstra(int sumber);
        int hitungRute(int sumber, int tujuan);
};

void bangunJaringan(Graph& g);

#endif