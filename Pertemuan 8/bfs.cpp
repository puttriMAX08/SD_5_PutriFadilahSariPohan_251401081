#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Graph {
private:
    int numVertices;
    vector<vector<int>> adjMatrix;

public:
    Graph(int V) {
        numVertices = V;
        adjMatrix.resize(numVertices, vector<int>(numVertices, 0));
    }

    void addEdge(int i, int j) {
        // i dan j dikurang satu supaya sesuai dengan angka di gambar
        i--;
        j--;
        if (i >= 0 && i < numVertices && j >= 0 && j < numVertices) {
            adjMatrix[i][j] = 1;
            adjMatrix[j][i] = 1; // karena graf tidak berarah
        } else {
            cout << "Indeks simpul tidak valid." << endl;
        }
    }

    void printAdjMatrix() {
        cout << "Adjacency Matrix:" << endl;
        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
    
    // ----- BAGIAN BFS -----
    void bfs(int startVertex) {
        vector<bool> visited(numVertices, false);
        queue<int> q;

        // Tandai simpul awal sudah dikunjungi dan masukkan ke antrian
        cout << startVertex;
        getchar();
        visited[startVertex] = true;
        q.push(startVertex); // q = [0]

        cout << "Breadth-First Traversal (dari vertex " << startVertex << "):" << endl;

        // TODO: isi logika BFS di bawah ini bersama-sama!
        // 1. Tandai simpul awal sudah dikunjungi dan masukkan ke antrian
        // 2. Selama antrian belum kosong:
        //    - Ambil simpul terdepan (front)
        //    - Cetak simpulnya
        //    - Kunjungi semua tetangga yang belum dikunjungi
        //      dan masukkan ke antrian

        while (!q.empty()) {
            
            //STUDY PURPOSE ONLY: Visualization track
            cout << "Q front => " << q.front();
            getchar();

            int currentVertex = q.front(); // 0 -> front kita..;  sekarang 1 -> front
            q.pop(); // q = [NULL]

            cout << currentVertex + 1 << "\n";

            for (int i = 0; i < numVertices; i++) {
                //STUDY PURPOSE ONLY: Visualization track
                cout << "adjMatrix["<<currentVertex<<"]["<<i<<"]\n";
                if (adjMatrix[currentVertex][i] == 1 && !visited[i]) {
                    //STUDY PURPOSE ONLY: Visualization track
                    cout << "VISIT!\n";
                    visited[i] = true;
                    q.push(i); // q = [1]
                }
            }
        }
        cout << endl;
    }
};

int main() {
    Graph g(8);

    // Parameter fungsi addEdge sekarang menerima angka sesuai gambar
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(2, 5);
    g.addEdge(3, 6);
    g.addEdge(4, 7);
    g.addEdge(6, 8);

    // Cetak adjacency matrix untuk melihat representasi graf
    g.printAdjMatrix();
    cout << endl;

    // Panggil fungsi BFS mulai dari vertex 0 (yakni simpul 1)
    g.bfs(0);

    return 0;
}