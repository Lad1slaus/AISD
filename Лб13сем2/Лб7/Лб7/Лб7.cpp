#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите N: ";
    cin >> n;

    if (n <= 0)
    {
        cout << 0 << endl;
        return 0;
    }

    int* a = new int[n];
    int* len = new int[n];
    int* prev = new int[n];

    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        len[i] = 1;
        prev[i] = -1;
    }

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (a[j] < a[i] && len[j] + 1 > len[i])
            {
                len[i] = len[j] + 1;
                prev[i] = j;
            }
        }
    }

        int best = 0;
    for (int i = 1; i < n; i++)
        if (len[i] >= len[best])
            best = i;

    int count = len[best];
    int* result = new int[count];


    int k = count - 1;
    for (int i = best; i != -1; i = prev[i])
        result[k--] = a[i];

    cout << count << endl;
    for (int i = 0; i < count; i++)
    {
        cout << result[i];
        if (i < count - 1)
            cout << ", ";
    }
    cout << endl;

    delete[] a;
    delete[] len;
    delete[] prev;
    delete[] result;

    return 0;
}