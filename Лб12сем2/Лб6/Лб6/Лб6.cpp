#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

//Узел дерева Хаффмана
struct Node {
    string symbol;   
    int freq;        
    int left;       
    int right;       
};

//Глобальный массив узлов дерева
Node* nodes = nullptr;
int nodeCount = 0;

struct MinHeap {
    int* data;
    int size;

    MinHeap(int capacity) {
        data = new int[capacity];
        size = 0;
    }

    ~MinHeap() {
        delete[] data;
    }

    //Сравнение узлов
    bool less(int a, int b) {
        if (nodes[a].freq != nodes[b].freq) return nodes[a].freq < nodes[b].freq;
        return a < b;
    }

    //Просеивание элемента вверх
    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (less(data[i], data[parent])) {
                int tmp = data[i];
                data[i] = data[parent];
                data[parent] = tmp;
                i = parent;
            }
            else break;
        }
    }

    //Просеивание элемента вниз
    void siftDown(int i) {
        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int smallest = i;
            if (l < size && less(data[l], data[smallest])) smallest = l;
            if (r < size && less(data[r], data[smallest])) smallest = r;
            if (smallest == i) break;
            int tmp = data[i];
            data[i] = data[smallest];
            data[smallest] = tmp;
            i = smallest;
        }
    }

    //Добавление элемента
    void push(int value) {
        data[size] = value;
        size++;
        siftUp(size - 1);
    }

    //Извлечение минимального элемента
    int pop() {
        int top = data[0];
        size--;
        data[0] = data[size];
        siftDown(0);
        return top;
    }
};

int utf8Length(unsigned char c) {
    if (c < 0x80) return 1;
    if ((c >> 5) == 0x6) return 2;
    if ((c >> 4) == 0xE) return 3;
    if ((c >> 3) == 0x1E) return 4;
    return 1;
}

//Печать символа в читаемом виде
string printable(const string& s) {
    if (s == " ") return "[пробел]";
    if (s == "\t") return "[табуляция]";
    return s;
}

//Рекурсивный обход дерева для формирования кодов
void buildCodes(int index, const string& current, string* symbols, string* codes, int uniqueCount) {
    if (index == -1) return;
    //Лист дерева
    if (nodes[index].left == -1 && nodes[index].right == -1) {
        for (int i = 0; i < uniqueCount; i++) {
            if (symbols[i] == nodes[index].symbol) {
                //Если в тексте один уникальный символ, код будет "0"
                codes[i] = current.empty() ? "0" : current;
                break;
            }
        }
        return;
    }
    //Влево добавляем 0, вправо добавляем 1
    buildCodes(nodes[index].left, current + "0", symbols, codes, uniqueCount);
    buildCodes(nodes[index].right, current + "1", symbols, codes, uniqueCount);
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << "Введите текст: ";
    string text;
    getline(cin, text);

    if (text.empty()) {
        cout << "Текст пустой" << endl;
        return 0;
    }

    //Разбиение текста на символы
    int textLen = (int)text.size();
    string* chars = new string[textLen];
    int charCount = 0;
    for (int i = 0; i < textLen;) {
        int len = utf8Length((unsigned char)text[i]);
        if (i + len > textLen) len = textLen - i;
        chars[charCount] = text.substr(i, len);
        charCount++;
        i += len;
    }

    //Подсчет частот символов
    string* symbols = new string[charCount];
    int* freqs = new int[charCount];
    int uniqueCount = 0;
    for (int i = 0; i < charCount; i++) {
        int found = -1;
        for (int j = 0; j < uniqueCount; j++) {
            if (symbols[j] == chars[i]) {
                found = j;
                break;
            }
        }
        if (found == -1) {
            symbols[uniqueCount] = chars[i];
            freqs[uniqueCount] = 1;
            uniqueCount++;
        }
        else {
            freqs[found]++;
        }
    }

    //Сортировка таблицы по убыванию частоты 
    for (int i = 0; i < uniqueCount - 1; i++) {
        for (int j = 0; j < uniqueCount - 1 - i; j++) {
            if (freqs[j] < freqs[j + 1]) {
                int tf = freqs[j];
                freqs[j] = freqs[j + 1];
                freqs[j + 1] = tf;
                string ts = symbols[j];
                symbols[j] = symbols[j + 1];
                symbols[j + 1] = ts;
            }
        }
    }

    //Вывод таблицы встречаемости
    cout << endl << "А) Таблица встречаемости символов" << endl;
    cout << "Символ\t\tКоличество\tПроцент" << endl;
    for (int i = 0; i < uniqueCount; i++) {
        double percent = 100.0 * freqs[i] / charCount;
        //Округление процента до двух знаков
        int p = (int)(percent * 100 + 0.5);
        cout << printable(symbols[i]) << "\t\t" << freqs[i] << "\t\t" << p / 100 << "." << (p % 100 < 10 ? "0" : "") << p % 100 << "%" << endl;
    }

    //Создание массива узлов дерева
    nodes = new Node[2 * uniqueCount];
    nodeCount = 0;
    MinHeap heap(2 * uniqueCount);

    //Создание листьев и добавление их в кучу
    for (int i = 0; i < uniqueCount; i++) {
        nodes[nodeCount].symbol = symbols[i];
        nodes[nodeCount].freq = freqs[i];
        nodes[nodeCount].left = -1;
        nodes[nodeCount].right = -1;
        heap.push(nodeCount);
        nodeCount++;
    }

    //Построение дерева: объединяем два узла с наименьшими частотами
    while (heap.size > 1) {
        int a = heap.pop();
        int b = heap.pop();
        nodes[nodeCount].symbol = "";
        nodes[nodeCount].freq = nodes[a].freq + nodes[b].freq;
        nodes[nodeCount].left = a;
        nodes[nodeCount].right = b;
        heap.push(nodeCount);
        nodeCount++;
    }
    int root = heap.pop();

    //Формирование кодовых последовательностей
    string* codes = new string[uniqueCount];
    buildCodes(root, "", symbols, codes, uniqueCount);

    //Вывод таблицы соответствия символов и кодов
    cout << endl << "Б) Таблица соответствия символов и кодов" << endl;
    cout << "Символ\t\tКод" << endl;
    for (int i = 0; i < uniqueCount; i++) {
        cout << printable(symbols[i]) << "\t\t" << codes[i] << endl;
    }

    //Формирование выходной последовательности
    string encoded = "";
    for (int i = 0; i < charCount; i++) {
        for (int j = 0; j < uniqueCount; j++) {
            if (symbols[j] == chars[i]) {
                encoded += codes[j];
                break;
            }
        }
    }

    cout << endl << "В) Выходная последовательность" << endl;
    cout << encoded << endl;

    int originalBits = (int)text.size() * 8;
    int encodedBits = (int)encoded.size();
    cout << endl << "Размер исходного текста: " << originalBits << " бит" << endl;
    cout << "Размер закодированного текста: " << encodedBits << " бит" << endl;

    //Проверка: декодирование последовательности обратно в текст
    string decoded = "";
    int current = root;
    for (int i = 0; i < encodedBits; i++) {
        //Если в дереве один лист, декодируем каждый бит как этот символ
        if (nodes[root].left == -1) {
            decoded += nodes[root].symbol;
            continue;
        }
        if (encoded[i] == '0') current = nodes[current].left;
        else current = nodes[current].right;
        //Дошли до листа
        if (nodes[current].left == -1 && nodes[current].right == -1) {
            decoded += nodes[current].symbol;
            current = root;
        }
    }
    cout << "Декодированный текст: " << decoded << endl;

    //Освобождение памяти
    delete[] chars;
    delete[] symbols;
    delete[] freqs;
    delete[] codes;
    delete[] nodes;

    return 0;
}