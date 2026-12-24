#include <iostream>
#include <climits>

using namespace std;

const int N = 8;

const int MAXN = 100;

struct Edge {
    int from;
    int to;
    int weight;
};

Edge sourceEdges[] = {
    {1, 2, 2},
    {2, 3, 3},
    {1, 4, 8},
    {4, 6, 3},
    {2, 5, 5},
    {5, 7, 4},
    {3, 5, 12},
    {5, 8, 8},
    {3, 8, 7},
    {6, 7, 6},
    {7, 8, 9},
    {1, 5, 10},
    {2, 4, 2},
    {4, 5, 14},
    {4, 7, 1},
    {6, 5, 11}
};

//количество ребер
const int M = sizeof(sourceEdges) / sizeof(sourceEdges[0]);

//массивы для системы непересекающихся множеств
int parentSet[MAXN];
int rankSet[MAXN];

//заполняем массивы так, чтобы каждая вершина изначально была отдельным множеством
void dsuInit(int n) {
    for (int i = 1; i <= n; i++) {
        parentSet[i] = i;
        rankSet[i] = 0;
    }
}

//поиск представителя множества, к которому принадлежит вершина x, со сжатием путей
int dsuFind(int x) {
    if (parentSet[x] != x) {
        parentSet[x] = dsuFind(parentSet[x]);
    }
    return parentSet[x];
}

//объединение множеств двух вершин, возвращает false если они уже в одном множестве
bool dsuUnite(int x, int y) {
    int rx = dsuFind(x);
    int ry = dsuFind(y);

    //если корни совпали, значит ребро создаст цикл, объединять не нужно
    if (rx == ry) {
        return false;
    }

    //подвешиваем множество с меньшим рангом к множеству с большим рангом
    if (rankSet[rx] < rankSet[ry]) {
        int tmp = rx;
        rx = ry;
        ry = tmp;
    }
    parentSet[ry] = rx;
    if (rankSet[rx] == rankSet[ry]) {
        rankSet[rx]++;
    }
    return true;
}

void sortEdges(Edge edges[], int m) {
    for (int i = 0; i < m - 1; i++) {
        int minIndex = i;
        //ищем среди оставшихся ребер то, у которого вес меньше всего
        for (int j = i + 1; j < m; j++) {
            if (edges[j].weight < edges[minIndex].weight) {
                minIndex = j;
            }
        }
        //меняем местами найденное ребро с текущим на позиции i
        if (minIndex != i) {
            Edge tmp = edges[i];
            edges[i] = edges[minIndex];
            edges[minIndex] = tmp;
        }
    }
}

//печать списка ребер остовного дерева и подсчет его суммарного веса
void printMST(Edge mst[], int count) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        cout << "v" << mst[i].from << " -- v" << mst[i].to << "  вес: " << mst[i].weight << endl;
        total += mst[i].weight;
    }
    cout << "суммарный вес остовного дерева: " << total << endl;
}

//алгоритм Прима
//результат записывается в массив result, функция возвращает количество ребер дерева
int primMST(int graph[MAXN][MAXN], int n, Edge result[]) {
    bool inMST[MAXN];
    int minEdge[MAXN];
    int treeParent[MAXN];

    //изначально ни одна вершина не в дереве, а расстояния до дерева бесконечны
    for (int i = 1; i <= n; i++) {
        inMST[i] = false;
        minEdge[i] = INT_MAX;
        treeParent[i] = -1;
    }

    //стартуем построение дерева с вершины номер 1
    minEdge[1] = 0;

    int edgeCount = 0;
    for (int count = 1; count <= n; count++) {
        //ищем еще не включенную в дерево вершину с минимальным весом подключения
        int u = -1;
        for (int v = 1; v <= n; v++) {
            if (!inMST[v] && (u == -1 || minEdge[v] < minEdge[u])) {
                u = v;
            }
        }

        //если такой вершины нет или она недостижима, граф несвязный, пропускаем ее
        if (u == -1 || minEdge[u] == INT_MAX) {
            continue;
        }

        inMST[u] = true;

        //добавляем ребро, которым вершина u присоединилась к дереву, кроме старта
        if (treeParent[u] != -1) {
            result[edgeCount].from = treeParent[u];
            result[edgeCount].to = u;
            result[edgeCount].weight = minEdge[u];
            edgeCount++;
        }

        //обновляем минимальные веса подключения для соседей добавленной вершины
        for (int v = 1; v <= n; v++) {
            int w = graph[u][v];
            if (w != 0 && !inMST[v] && w < minEdge[v]) {
                minEdge[v] = w;
                treeParent[v] = u;
            }
        }
    }

    return edgeCount;
}

//строит остовное дерево на основе списка ребер графа
//результат записывается в массив result, функция возвращает количество ребер дерева
int kruskalMST(Edge edges[], int m, int n, Edge result[]) {
    static Edge sorted[MAXN * MAXN];

    //копируем ребра во временный массив
    for (int i = 0; i < m; i++) {
        sorted[i] = edges[i];
    }

    dsuInit(n);
    sortEdges(sorted, m);

    int edgeCount = 0;
    for (int i = 0; i < m; i++) {
        //добавляем ребро только если его концы лежат в разных множествах
        if (dsuUnite(sorted[i].from, sorted[i].to)) {
            result[edgeCount] = sorted[i];
            edgeCount++;
        }
        //как только набрали n-1 ребро, остовное дерево построено полностью
        if (edgeCount == n - 1) {
            break;
        }
    }

    return edgeCount;
}

int main() {
    setlocale(LC_ALL, "ru");
    static int graph[MAXN][MAXN];
    static Edge primResult[MAXN];
    static Edge kruskalResult[MAXN];

    //заполняем матрицу смежности нулями, ноль означает отсутствие ребра
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            graph[i][j] = 0;
        }
    }

    //переносим зашитый в код список ребер в матрицу смежности для алгоритма Прима

    for (int i = 0; i < M; i++) {
        int u = sourceEdges[i].from;
        int v = sourceEdges[i].to;
        int w = sourceEdges[i].weight;
        graph[u][v] = w;
        graph[v][u] = w;
    }

    cout << "граф: " << N << " вершин, " << M << " ребер" << endl;

    cout << endl << "минимальное остовное дерево, алгоритм Прима:" << endl;
    int primCount = primMST(graph, N, primResult);
    printMST(primResult, primCount);
    //если ребер меньше чем N-1, значит граф оказался несвязным
    if (primCount < N - 1) {
        cout << "внимание: граф несвязный, дерево построено не для всех вершин" << endl;
    }

    cout << endl << "минимальное остовное дерево, алгоритм Краскала:" << endl;
    int kruskalCount = kruskalMST(sourceEdges, M, N, kruskalResult);
    printMST(kruskalResult, kruskalCount);
    if (kruskalCount < N - 1) {
        cout << "внимание: граф несвязный, дерево построено не для всех вершин" << endl;
    }

    return 0;
}