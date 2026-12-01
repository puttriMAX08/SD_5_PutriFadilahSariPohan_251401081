//Kruskal
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int from;
    int to;
    int weight;
};

class DisjointSet {
private:
    vector<int> parent;

public:
    DisjointSet(int numberOfVertices) {
        parent.resize(numberOfVertices + 1);
        for (int vertex = 1; vertex <= numberOfVertices; vertex++) {
            parent[vertex] = vertex;
        }
    }

    int find(int vertex) {
        if (parent[vertex] != vertex) {
            parent[vertex] = find(parent[vertex]);
        }
        return parent[vertex];
    }

    bool unite(int first, int second) {
        int firstRoot = find(first);
        int secondRoot = find(second);

        if (firstRoot == secondRoot) {
            return false;
        }

        parent[firstRoot] = secondRoot;
        return true;
    }
};

int main() {
    int numberOfVertices;
    int numberOfEdges;

    cout << "Masukkan jumlah simpul dan sisi: ";
    cin >> numberOfVertices >> numberOfEdges;

    vector<Edge> edges(numberOfEdges);
    cout << "Masukkan setiap sisi (simpul1 simpul2 bobot):\n";
    for (Edge &edge : edges) {
        cin >> edge.from >> edge.to >> edge.weight;
    }

    sort(edges.begin(), edges.end(), [](const Edge &first, const Edge &second) {
        return first.weight < second.weight;
    });

    DisjointSet sets(numberOfVertices);
    vector<Edge> mst;
    long long totalWeight = 0;

    for (const Edge &edge : edges) {
        if (sets.unite(edge.from, edge.to)) {
            mst.push_back(edge);
            totalWeight += edge.weight;

            if (mst.size() == static_cast<size_t>(numberOfVertices - 1)) {
                break;
            }
        }
    }

    if (mst.size() != static_cast<size_t>(numberOfVertices - 1)) {
        cout << "Graf tidak terhubung, sehingga MST tidak dapat dibuat.\n";
        return 0;
    }

    cout << "\nSisi-sisi pada MST:\n";
    for (const Edge &edge : mst) {
        cout << edge.from << " - " << edge.to
             << " (bobot " << edge.weight << ")\n";
    }
    cout << "Total bobot MST: " << totalWeight << '\n';

    return 0;
}