#include <iostream>
using namespace std;

void HanoiTower(int n, int from, int to, int sup, int& stepCount) {
    if (n == 0) return;

    HanoiTower(n - 1, from, sup, to, stepCount);

    stepCount++;
    cout << stepCount << ". Переместить диск " << n
        << " с " << from << " на " << to << " стержень" << endl;

    HanoiTower(n - 1, sup, to, from, stepCount);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int N;
    int i, k;
   
    cout << " Ханойская башня " << endl;

    cout << "Введите количество дисков " << endl;
    cin >> N;
  
    cout << "Введите номер исходного стержня i 1-3: ";
    cin >> i;
    while (i < 1 || i > 3) {
        cout << "Номер стержня должен быть от 1 до 3. Введите i: ";
        cin >> i;
    }

    cout << "Введите номер конечного стержня k 1-3: ";
    cin >> k;
    while (k < 1 || k > 3 || k == i) {
        cout << "Номер стержня должен быть от 1 до 3 и отличаться от исходного. Введите k: ";
        cin >> k;
    }

    int sup = 6 - i - k;

    cout << "Последовательность перемещений " << N
        << " дисков с " << i << " на " << k << " стержень:\n" << endl;

    int stepCount = 0;
    HanoiTower(N, i, k, sup, stepCount);

    cout << "Всего перемещений: " << stepCount << endl;

    return 0;
}