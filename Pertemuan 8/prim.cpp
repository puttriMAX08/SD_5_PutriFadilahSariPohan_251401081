// Prim
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

struct Neighbor {
    int vertex;
    int weight;
};

struct Edge {
    int from;
    int to;
    int weight;
};

int main() {
    int numberOfVertices;
    int numberOfEdges;

    cout << "Masukkan jumlah simpul dan sisi: ";
    cin >> numberOfVertices >> numberOfEdges;

    vector<vector<Neighbor>> graph(numberOfVertices + 1);
    cout << "Masukkan setiap sisi (simpul1 simpul2 bobot):\n";
    for (int i = 0; i < numberOfEdges; i++) {
        int firstVertex;
        int secondVertex;
        int weight;
        cin >> firstVertex >> secondVertex >> weight;

        graph[firstVertex].push_back({secondVertex, weight});
        graph[secondVertex].push_back({firstVertex, weight});
    }

    vector<bool> visited(numberOfVertices + 1, false);
    vector<long long> minimumWeight(
        numberOfVertices + 1, numeric_limits<long long>::max());
    vector<int> parent(numberOfVertices + 1, -1);
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> edgesToCheck;

    minimumWeight[1] = 0;
    edgesToCheck.push({0, 1});

    vector<Edge> mst;
    long long totalWeight = 0;

    while (!edgesToCheck.empty()) {
        int currentVertex = edgesToCheck.top().second;
        edgesToCheck.pop();

        if (visited[currentVertex]) {
            continue;
        }

        visited[currentVertex] = true;

        if (parent[currentVertex] != -1) {
            mst.push_back({parent[currentVertex], currentVertex,
                           static_cast<int>(minimumWeight[currentVertex])});
            totalWeight += minimumWeight[currentVertex];
        }

        for (const Neighbor &neighbor : graph[currentVertex]) {
            if (!visited[neighbor.vertex] &&
                neighbor.weight < minimumWeight[neighbor.vertex]) {
                minimumWeight[neighbor.vertex] = neighbor.weight;
                parent[neighbor.vertex] = currentVertex;
                edgesToCheck.push({neighbor.weight, neighbor.vertex});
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