#include <iostream>
#include <iomanip>

using namespace std;


const int N = 10; // Количество вершин


const int E = 11; // Количество рёбер

// Структура для хранения ребра
struct Edge {
    int from; // начальная вершина ребра
    int to;   // конечная вершина ребра
};

const Edge edges[E] = {
    {1, 2},
    {1, 5},
    {2, 7},
    {2, 8},
    {3, 8},
    {5, 6},
    {7, 8},
    {4, 6},
    {4, 9},
    {6, 9},
    {9, 10}
};


// Список рёбер

class GraphEdgeList {
private:
    Edge edges[E]; // массив рёбер, копия глобального edges[]

public:

    //  копируем рёбра из глобального массива
    GraphEdgeList() {
        for (int i = 0; i < E; i++) {
            // ::edges — обращение к глобальному массиву
            edges[i] = ::edges[i];
        }
    }

     //Поиск соседей вершины ,  Результат записывается в массив result,
    // функция возвращает количество найденных соседей.
    int getNeighbors(int vertex, int result[]) const {
        int count = 0;

        // Перебираем все рёбра, чтобы найти соседей вершины.
        for (int i = 0; i < E; i++) {
            if (edges[i].from == vertex) {
                result[count++] = edges[i].to; // вершина является началом ребра.
            }
            else if (edges[i].to == vertex) {
                result[count++] = edges[i].from; // вершина является концом ребра (граф неориентированный).
            }
        }

        return count; // возвращаем число найденных соседей.
    }

    // Поиск в ширину
    void BFS(int start) const {
        bool visited[N + 1] = {}; // массив посещённых вершин
        int queue[N];             // очередь на массиве, каждая вершина добавляется ровно один раз.
        int front = 0;            // указатель на начало очереди
        int rear = 0;             // указатель на конец очереди

        visited[start] = true;
        queue[rear++] = start; // помещаем начальную вершину в очередь.

        while (front < rear) { 
            int vertex = queue[front++]; // извлекаем вершину из начала очереди.

            cout << vertex << " "; // выводим 

            int neighbors[N];
            int count = getNeighbors(vertex, neighbors); // получаем всех соседей (O(E)).

            for (int i = 0; i < count; i++) {
                int next = neighbors[i];

                if (!visited[next]) { // если сосед ещё не посещён — добавляем в очередь.
                    visited[next] = true;
                    queue[rear++] = next;
                }
            }
        }

        cout << endl;
    }

    // Рекурсивная часть DFS
    void DFSVisit(
        int vertex,
        bool visited[]
    ) const {
        visited[vertex] = true;

        cout << vertex << " "; // выводим вершину при входе в рекурсию.

        int neighbors[N];
        int count = getNeighbors(vertex, neighbors);

        for (int i = 0; i < count; i++) {
            int next = neighbors[i];

            if (!visited[next]) {
                DFSVisit(next, visited); // уходим вглубь по первому непосещённому соседу.
            }
        }
    }

    // Поиск в глубину
    void DFS(int start) const {
        bool visited[N + 1] = {};

        DFSVisit(start, visited);

        cout << endl;
    }
};


// Матрица смежности

class GraphAdjMatrix {
private:
    int matrix[N][N]; // квадратная матрица N×N. matrix[i][j] = 1, если есть ребро i—j.

public:

    //  заполняем матрицу по списку рёбер
    GraphAdjMatrix() {

        // Изначально все элементы равны 0
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                matrix[i][j] = 0; // обнуляем матрицу — O(V²).
            }
        }

        // Добавление рёбер
        for (int i = 0; i < E; i++) {
            int from = edges[i].from - 1; // -1, потому что вершины нумеруются с 1, а индексы массива — с 0.
            int to = edges[i].to - 1;

            matrix[from][to] = 1;
            matrix[to][from] = 1; // граф неориентированный — матрица симметрична.
        }
    }

    // Получение соседей вершины
    int getNeighbors(int vertex, int result[]) const {
        int count = 0;
        int row = vertex - 1; // переводим номер вершины в индекс строки.

        // Перебираем всю строку матрицы — O(V), независимо от числа соседей.
        for (int i = 0; i < N; i++) {
            if (matrix[row][i] == 1) {
                result[count++] = i + 1; // +1 — обратно к нумерации вершин с 1.
            }
        }

        return count;
    }

    // Поиск в ширину
    void BFS(int start) const {
        bool visited[N + 1] = {};
        int queue[N];
        int front = 0;
        int rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        while (front < rear) {
            int vertex = queue[front++];

            cout << vertex << " ";

            int neighbors[N];
            int count = getNeighbors(vertex, neighbors); // O(V) на каждую вершину.

            for (int i = 0; i < count; i++) {
                int next = neighbors[i];

                if (!visited[next]) {
                    visited[next] = true;
                    queue[rear++] = next;
                }
            }
        }

        cout << endl;
    }

    // Рекурсивная часть DFS
    void DFSVisit(
        int vertex,
        bool visited[]
    ) const {
        visited[vertex] = true;

        cout << vertex << " ";

        int neighbors[N];
        int count = getNeighbors(vertex, neighbors);

        for (int i = 0; i < count; i++) {
            int next = neighbors[i];

            if (!visited[next]) {
                DFSVisit(next, visited);
            }
        }
    }

    // Поиск в глубину
    void DFS(int start) const {
        bool visited[N + 1] = {};

        DFSVisit(start, visited);

        cout << endl;
    }

    // Вывод матрицы смежности
    void print() const {
        cout << "Матрица смежности:\n\n";

        cout << "    "; // отступ для заголовка столбцов.

        for (int i = 0; i < N; i++) {
            cout << setw(3) << i + 1; // setw(3) — ширина поля 3 символа для ровных столбцов.
        }

        cout << endl;

        for (int i = 0; i < N; i++) {
            cout << setw(3) << i + 1; // заголовок строки — номер вершины.

            for (int j = 0; j < N; j++) {
                cout << setw(3) << matrix[i][j];
            }

            cout << endl;
        }
    }
};


// Список смежности

// Элемент связного списка
struct Node {
    int vertex;    // номер соседней вершины.
    Node* next;    // указатель на следующий элемент списка.
};


class GraphAdjList {
private:
    Node* adj[N]; // массив указателей на головы списков. adj[i] — список соседей вершины i+1.

public:

    //  инициализируем пустые списки и добавляем рёбра
    GraphAdjList() {

        for (int i = 0; i < N; i++) {
            adj[i] = nullptr; // инициализируем все списки пустыми.
        }

        // Добавление всех рёбер
        for (int i = 0; i < E; i++) {
            addEdge(edges[i].from, edges[i].to); // добавляем ребро в обе стороны, т.к. граф неориентированный.
            addEdge(edges[i].to, edges[i].from); // именно поэтому каждое ребро хранится дважды.
        }
    }

    // Деструктор , освобождение памяти
    ~GraphAdjList() {
        // без деструктора все Node, созданные через new, останутся в памяти (утечка).
        for (int i = 0; i < N; i++) {
            Node* current = adj[i];

            while (current != nullptr) {
                Node* next = current->next; // сохраняем следующий узел, прежде чем удалить текущий.
                delete current;
                current = next;
            }
        }
    }

    // Добавление вершины в список соседей
    void addEdge(int from, int to) {
        Node* newNode = new Node;

        newNode->vertex = to;
        newNode->next = nullptr;

        if (adj[from - 1] == nullptr) {
            adj[from - 1] = newNode; // список пуст — новый узел становится головой.
        }
        else {
            Node* current = adj[from - 1];

            while (current->next != nullptr) {
                current = current->next; // идём до конца списка.
            }

            current->next = newNode; // добавляем в конец — порядок соседей сохраняется.
        }
    }

    // Поиск в ширину
    void BFS(int start) const {
        bool visited[N + 1] = {};
        int queue[N];
        int front = 0;
        int rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        while (front < rear) {
            int vertex = queue[front++];

            cout << vertex << " ";

            Node* current = adj[vertex - 1];

            while (current != nullptr) { // перебираем только реальных соседей — O(deg(v)).
                int next = current->vertex;

                if (!visited[next]) {
                    visited[next] = true;
                    queue[rear++] = next;
                }

                current = current->next;
            }
        }

        cout << endl;
    }

    // Рекурсивная часть DFS
    void DFSVisit(
        int vertex,
        bool visited[]
    ) const {
        visited[vertex] = true;

        cout << vertex << " ";

        Node* current = adj[vertex - 1];

        while (current != nullptr) {
            int next = current->vertex;

            if (!visited[next]) {
                DFSVisit(next, visited);
            }

            current = current->next;
        }
    }

    // Поиск в глубину
    void DFS(int start) const {
        bool visited[N + 1] = {};

        DFSVisit(start, visited);

        cout << endl;
    }

    // Вывод списка смежности
    void print() const {
        cout << "Список смежности:\n\n";

        for (int i = 0; i < N; i++) {
            cout << i + 1 << ": ";

            Node* current = adj[i];

            while (current != nullptr) {
                cout << current->vertex << " ";
                current = current->next;
            }

            cout << endl;
        }
    }
};


// Точка входа

int main() {
    setlocale(LC_ALL, "ru"); // русский язык для вывода в консоль.
    int start = 1;           // стартовая вершина для обоих обходов.

    cout << "Граф, список ребер\n";

    GraphEdgeList graph1;

    cout << "BFS от вершины " << start << ": ";
    graph1.BFS(start);

    cout << "DFS от вершины " << start << ": ";
    graph1.DFS(start);

    cout << "Матрица смежности" << endl;

    GraphAdjMatrix graph2;

    graph2.print();

    cout << "\nBFS от вершины " << start << ": ";
    graph2.BFS(start);

    cout << "DFS от вершины " << start << ": ";
    graph2.DFS(start);

    cout << "Список смежности" << endl;

    GraphAdjList graph3;

    graph3.print();

    cout << "\nBFS от вершины " << start << ": ";
    graph3.BFS(start);

    cout << "DFS от вершины " << start << ": ";
    graph3.DFS(start);

    return 0;
}