#include <iostream>
#include <string>
#include <chrono>
#include <Windows.h>
using namespace std;

struct Node {
    int phone;
    string name;
    Node* next;
};

class HashTable {
private:
    Node** table;
    int size;

    int hashFunction(int key) {
        return key % size;
    }

public:
    HashTable(int s) {
        size = s;
        table = new Node * [size];
        for (int i = 0; i < size; i++)
            table[i] = nullptr;
    }

    void insert(int phone, string name) {
        int index = hashFunction(phone);

        Node* newNode = new Node{ phone, name, table[index] };
        table[index] = newNode;
    }

    bool search(int phone) {
        int index = hashFunction(phone);
        Node* temp = table[index];

        while (temp != nullptr) {
            if (temp->phone == phone)
                return true;
            temp = temp->next;
        }
        return false;
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* temp = table[i];
            while (temp != nullptr) {
                Node* next = temp->next;
                delete temp;
                temp = next;
            }
        }
        delete[] table;
    }
};

void testSearch(HashTable& ht, int key) {
    auto start = chrono::high_resolution_clock::now();
    ht.search(key);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
    cout << "Время поиска: " << duration.count() << " наносекунды" << endl;
}

int main() {
    setlocale(LC_ALL, "ru");
    SetConsoleCP(1251);

    int sizes[] = { 16, 32, 64 };

    for (int s : sizes) {
        cout << "Размер таблицы: " << s << endl;

        HashTable ht(s);


        for (int i = 0; i < 1000; i++) {
            ht.insert(i * s, "Test"); 
        }

      
        testSearch(ht, s * 500);
    }

    return 0;
}