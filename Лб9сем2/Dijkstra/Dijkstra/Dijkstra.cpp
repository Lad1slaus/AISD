

#include <iostream>
#include <cctype>

using namespace std;

const int N = 9;                          // вершины A..I
const int INF = 1000000000;               // "бесконечность" (ребра нет / путь не найден)
const char NAMES[N + 1] = "ABCDEFGHI";

int w[N][N];                              // матрица весов (INF - ребра нет)

// Добавление неориентированного ребра
void addEdge(char a, char b, int weight) {
    int u = a - 'A';
    int v = b - 'A';
    w[u][v] = weight;
    w[v][u] = weight;
}

// Алгоритм Дейкстры.
// dist[v]   - кратчайшее расстояние от start до v
// parent[v] - предыдущая вершина на кратчайшем пути (-1, если её нет)
void dijkstra(int start, int dist[], int parent[]) {
    bool used[N];
    for (int i = 0; i < N; ++i) {
        dist[i] = INF;
        parent[i] = -1;
        used[i] = false;
    }
    dist[start] = 0;

    for (int iter = 0; iter < N; ++iter) {
        // выбираем непосещённую вершину с наименьшим расстоянием
        int u = -1;
        for (int i = 0; i < N; ++i)
            if (!used[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1 || dist[u] == INF) break;   // остальные недостижимы
        used[u] = true;

        for (int v = 0; v < N; ++v) {
            if (w[u][v] != INF && dist[u] + w[u][v] < dist[v]) {
                dist[v] = dist[u] + w[u][v];
                parent[v] = u;
            }
        }
    }
}

// Печать пути от стартовой вершины до v (рекурсивно по parent)
void printPath(const int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        cout << " -> ";
    }
    cout << NAMES[v];
}

int main() {

    setlocale(LC_ALL , "ru");

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            w[i][j] = INF;

    // Граф из задания
    addEdge('A', 'B', 7);
    addEdge('A', 'C', 10);
    addEdge('B', 'G', 27);
    addEdge('B', 'F', 9);
    addEdge('C', 'F', 8);
    addEdge('C', 'E', 31);
    addEdge('F', 'H', 11);
    addEdge('H', 'D', 17);
    addEdge('H', 'I', 15);
    addEdge('G', 'I', 15);
    addEdge('E', 'D', 32);
    addEdge('D', 'I', 21);

    cout << "Алгоритм Дейкстры. Вершины графа: A B C D E F G H I\n";

    while (true) {
        cout << "\nВведите стартовую вершину (0 - выход): ";
        char c;
        if (!(cin >> c) || c == '0') break;

        int start = toupper((unsigned char)c) - 'A';
        if (start < 0 || start >= N) {
            cout << "Такой вершины нет. Допустимы буквы A-I.\n";
            continue;
        }

        int dist[N], parent[N];
        dijkstra(start, dist, parent);

        cout << "\nРасстояния от вершины " << NAMES[start] << ":\n";
        for (int v = 0; v < N; ++v) {
            cout << "  " << NAMES[start] << " -> " << NAMES[v] << ": ";
            if (dist[v] == INF) {
                cout << "недостижима\n";
            }
            else {
                cout << dist[v] << "   (путь: ";
                printPath(parent, v);
                cout << ")\n";
            }
        }
    }
    return 0;
}