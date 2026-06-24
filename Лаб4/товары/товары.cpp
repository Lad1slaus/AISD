#include <iostream>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    setlocale(LC_ALL, "ru");
    int N;
    cout << "Введите количество товаров: ";
    cin >> N;

    int a[10000];

    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100 + 1;
        cout << a[i] << " ";
    }
    cout << "\n";

    for (int i = 0; i < N - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < N; j++) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }

        int temp = a[i];
        a[i] = a[minIndex];
        a[minIndex] = temp;
    }

    for (int i = 0; i < N; i++) {
        cout << a[i] << " ";
    }
    cout << "\n";

    int result[10000];

    int left = 0;        
    int right = N - 1;   
    int k = 0;


    while (left <= right) {
        if (left <= right) {
            result[k++] = a[right--]; 
        }
        if (left <= right) {
            result[k++] = a[left++];  
        }
    }

    for (int i = 0; i < N; i++) {
        cout << result[i] << " ";
    }
    cout << "\n";

    int sum = 0;

    for (int i = 0; i < N; i += 2) {
        cout << result[i] << " ";
        sum += result[i];
    }

    cout << endl << "Сумма чека : " << sum << endl;

    return 0;
}