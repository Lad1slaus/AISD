
#include <iostream>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    setlocale(LC_ALL, "ru");
    int N;
    cout << "Введите количество участников: ";
    cin >> N;

    int a[10000];


    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100 + 1;
        cout << a[i] << " ";
    }
    cout << "\n";

    for (int i = 0; i < N - 1; i++) {
        int maxIndex = i;

        for (int j = i + 1; j < N; j++) {
            if (a[j] > a[maxIndex]) {
                maxIndex = j;
            }
        }

        int temp = a[i];
        a[i] = a[maxIndex];
        a[maxIndex] = temp;
    }

    for (int i = 0; i < N; i++) {
        cout << a[i] << " ";
    }
    cout << "\n";

    int uniqueCount = 1;
    int thirdScore = a[0];

    for (int i = 1; i < N; i++) {
        if (a[i] != a[i - 1]) {
            uniqueCount++;

            if (uniqueCount == 3) {
                thirdScore = a[i];
                break;
            }
        }
    }

    if (uniqueCount < 3) {
        thirdScore = a[N - 1];
    }

    cout << "Граница призёров 3 место: " << thirdScore << endl;

    int winners = 0;

    cout << "\nПризёры:";
    for (int i = 0; i < N; i++) {
        if (a[i] >= thirdScore) {
            cout << a[i] << " ";
            winners++;
        }
    }

    cout << endl << "Количество призёров: " << winners << endl;

    return 0;
}