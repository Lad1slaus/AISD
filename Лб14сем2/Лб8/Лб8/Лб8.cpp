#include <windows.h>
#include <iostream>
#include <string>

using namespace std;

struct Item
{
    string name;
    int weight;
    long long cost;
};

int main()
{    
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ru");


    int N;
    int count;

    cout << "Введите вместимость рюкзака: ";
    cin >> N;

    if (cin.fail() || N < 0)
    {
        cout << "Ошибка: некорректная вместимость рюкзака." << endl;
        return 1;
    }

    cout << "Введите количество товаров: ";
    cin >> count;

    if (cin.fail() || count < 0)
    {
        cout << "Ошибка: некорректное количество товаров." << endl;
        return 1;
    }

    Item* items = new Item[count];

    for (int i = 0; i < count; i++)
    {
        cout << "\nТовар " << i + 1 << endl;

        cout << "Название: ";

        cin >> ws;

        getline(cin, items[i].name);

        cout << "Вес: ";
        cin >> items[i].weight;

        cout << "Стоимость: ";
        cin >> items[i].cost;

        if (cin.fail() || items[i].weight <= 0 || items[i].cost < 0)
        {
            cout << "Ошибка: некорректные данные товара." << endl;
            delete[] items;
            return 1;
        }
    }

    long long** dp = new long long* [count + 1];

    for (int i = 0; i <= count; i++)
    {
        dp[i] = new long long[N + 1];

        for (int j = 0; j <= N; j++)
        {
            dp[i][j] = 0;
        }
    }

    for (int i = 1; i <= count; i++)
    {
        for (int j = 0; j <= N; j++)
        {
            dp[i][j] = dp[i - 1][j];

            if (items[i - 1].weight <= j)
            {
                long long newCost =
                    dp[i - 1][j - items[i - 1].weight]
                    + items[i - 1].cost;

                if (newCost > dp[i][j])
                {
                    dp[i][j] = newCost;
                }
            }
        }
    }

    Item* selectedItems = new Item[count];
    int selectedCount = 0;
    int remainingWeight = N;

    for (int i = count; i > 0; i--)
    {
        if (dp[i][remainingWeight] != dp[i - 1][remainingWeight])
        {
            selectedItems[selectedCount] = items[i - 1];
            selectedCount++;

            remainingWeight -= items[i - 1].weight;
        }
    }

    if (selectedCount == 0)
    {
        cout << "\nВ рюкзак не положено ни одного товара." << endl;
    }
    else
    {
        cout << "\nВыбранные товары:" << endl;

        long long totalWeight = 0;

        for (int i = selectedCount - 1; i >= 0; i--)
        {
            cout << "\nНазвание: " << selectedItems[i].name << endl;
            cout << "Вес: " << selectedItems[i].weight << endl;
            cout << "Стоимость: " << selectedItems[i].cost << endl;

            totalWeight += selectedItems[i].weight;
        }

        cout << "\nОбщий вес: " << totalWeight << endl;
    }

    cout << "\nМаксимальная стоимость: " << dp[count][N] << endl;

    delete[] selectedItems;
    delete[] items;

    for (int i = 0; i <= count; i++)
    {
        delete[] dp[i];
    }

    delete[] dp;

    return 0;
}
