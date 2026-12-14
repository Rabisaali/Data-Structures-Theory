#include <iostream>
#include <climits>
using namespace std;

#define V 7
#define E 12

int graph[V][V] = {
    {0, 2, 4, 1, 0, 0, 0},
    {2, 0, 0, 3, 10, 0, 0},
    {4, 0, 0, 2, 0, 5, 0},
    {1, 3, 2, 0, 7, 8, 4},
    {0, 10, 0, 7, 0, 0, 6},
    {0, 0, 5, 8, 0, 0, 1},
    {0, 0, 0, 4, 6, 1, 0}
};

struct Edge {
    int u, v, weight;
};

Edge edges[E] = {
    {1, 2, 2},
    {1, 3, 4},
    {1, 4, 1},
    {2, 4, 3},
    {2, 5, 10},
    {3, 4, 2},
    {3, 6, 5},
    {4, 5, 7},
    {4, 6, 8},
    {4, 7, 4},
    {5, 7, 6},
    {6, 7, 1}
};

void dijkstra(int source) {

    int dist[V];
    int pred[V];
    bool visited[V] = {false};

    for(int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        pred[i] = -1;
    }

    dist[source] = 0;

    cout << "\nDIJKSTRA'S ALGORITHM\n";

    cout << "\nInitial Table:\n";
    cout << "Vertex\tDistance\tPredecessor\n";

    for(int i = 0; i < V; i++) {
        cout << i + 1 << "\t";
        
        if(dist[i] == INT_MAX) cout << "INF\t\t";
        else cout << dist[i] << "\t\t";

        if(pred[i] == -1) cout << "NULL\n";
        else cout << pred[i] + 1 << endl;
    }

    for(int count = 0; count < V; count++) {

        int minDist = INT_MAX;
        int u = -1;

        for(int i = 0; i < V; i++) {

            if(!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if(u == -1) break;

        visited[u] = true;

        for(int v = 0; v < V; v++) {

            if(graph[u][v] != 0 && !visited[v] &&
               dist[u] != INT_MAX) {

                if(dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    pred[v] = u;
                }
            }
        }

        cout << "\nAfter selecting Vertex " << u + 1 << ":\n";
        cout << "Vertex\tDistance\tPredecessor\n";

        for(int i = 0; i < V; i++) {

            cout << i + 1 << "\t";

            if(dist[i] == INT_MAX) cout << "INF\t\t";
            else cout << dist[i] << "\t\t";

            if(pred[i] == -1) cout << "NULL\n";
            else cout << pred[i] + 1 << endl;
        }
    }

    cout << "\nShortest Distance from 1 to 7: " << dist[6] << endl;

    int path[V];
    int size = 0;

    int current = 6;

    while(current != -1) {
        path[size++] = current;
        current = pred[current];
    }

    cout << "Shortest Path: ";
    for(int i = size - 1; i >= 0; i--) {
        cout << path[i] + 1;

        if(i != 0) cout << " -> ";
    }

    cout << endl;
}

void prim() {

    int key[V];
    int parent[V];
    bool included[V] = {false};

    for(int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        parent[i] = -1;
    }

    key[0] = 0;
    int totalCost = 0;

    cout << "\nPRIM'S ALGORITHM\n";

    for(int count = 0; count < V; count++) {

        int minKey = INT_MAX;
        int u = -1;

        for(int i = 0; i < V; i++) {

            if(!included[i] && key[i] < minKey) {
                minKey = key[i];
                u = i;
            }
        }

        if(u == -1) break;

        included[u] = true;

        if(parent[u] != -1) {

            cout << parent[u] + 1 << " - " << u + 1 << " : " << graph[u][parent[u]] << endl;
            totalCost += graph[u][parent[u]];
        }

        for(int v = 0; v < V; v++) {

            if(graph[u][v] != 0 && !included[v] &&
               graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "\nTotal MST Cost = " << totalCost << endl;
}


int findParent(int parent[], int x) {

    if(parent[x] == x) return x;

    return findParent(parent, parent[x]);
}

void unionSets(int parent[], int rank[], int x, int y) {

    int rootX = findParent(parent, x);
    int rootY = findParent(parent, y);

    if(rootX == rootY) return;

    if(rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    }
    else if(rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    }
    else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

void kruskal() {
    int parent[V];
    int rank[V] = {0};

    for(int i = 0; i < V; i++) {
        parent[i] = i;
    }

    for(int i = 0; i < E - 1; i++) {
        for(int j = 0; j < E - i - 1; j++) {

            if(edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    cout << "\nKRUSKAL'S ALGORITHM\n";

    cout << "\nEdges in ascending order:\n";

    for(int i = 0; i < E; i++) {
        cout << edges[i].u << " - " << edges[i].v << " : " << edges[i].weight << endl;
    }

    int totalCost = 0;
    int selected = 0;

    cout << "\nEdge Selection:\n";

    for(int i = 0; i < E && selected < V - 1; i++) {

        int u = edges[i].u - 1;
        int v = edges[i].v - 1;
        int rootU = findParent(parent, u);
        int rootV = findParent(parent, v);
        if(rootU != rootV) {

            cout << edges[i].u << " - " << edges[i].v << " : " << edges[i].weight << " SELECTED\n";
            unionSets(parent, rank, rootU, rootV);
            totalCost += edges[i].weight;
            selected++;
        }
        else {
            cout << edges[i].u << " - " << edges[i].v << " : " << edges[i].weight << " REJECTED (Cycle)\n";
        }
    }

    cout << "\nTotal MST Cost = " << totalCost << endl;
    cout << "Total Edges Selected = " << selected << endl;
}


int main() {

    dijkstra(0);
    prim();
    kruskal();

    return 0;
}
