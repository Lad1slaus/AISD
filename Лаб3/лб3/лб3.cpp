#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace chrono;

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main()
{
    setlocale(LC_ALL, "ru");

    int N;
    cout << "Введите число N: ";
    cin >> N;

    srand(time(0));

    int* A = new int[N];
    int* B = new int[N];
    int* C = new int[N];
    int* D = new int[N];
    int* E = new int[N];

    for (int i = 0; i < N; i++)
    {
        A[i] = rand() % 20;
    }

    cout << "\nИсходный массив:\n";
    for (int i = 0; i < N; i++)
    {
        cout << A[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < N; i++)
    {
        B[i] = C[i] = D[i] = E[i] = A[i];
    }

    // пузырьковая сортировка
    auto start = high_resolution_clock::now();

    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (B[j] > B[j + 1])
            {
                swap(B[j], B[j + 1]);
            }
        }
    }

    auto end = high_resolution_clock::now();

    cout << "\nПузырьковая сортировка:\n";
    for (int i = 0; i < N; i++)
    {
        cout << B[i] << " ";
    }

    cout << "\nВремя: "
        << duration_cast<nanoseconds>(end - start).count()
        << " ns\n";


    // сортировка вставками
    start = high_resolution_clock::now();

    for (int i = 1; i < N; i++)
    {
        int key = C[i];
        int j = i - 1;

        while (j >= 0 && C[j] > key)
        {
            C[j + 1] = C[j];
            j--;
        }

        C[j + 1] = key;
    }

    end = high_resolution_clock::now();

    cout << "\nСортировка вставками:\n";
    for (int i = 0; i < N; i++)
    {
        cout << C[i] << " ";
    }

    cout << "\nВремя: "
        << duration_cast<nanoseconds>(end - start).count()
        << " ns\n";


    // сортировка выбором
    start = high_resolution_clock::now();

    for (int i = 0; i < N - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < N; j++)
        {
            if (D[j] < D[minIndex])
            {
                minIndex = j;
            }
        }

        swap(D[i], D[minIndex]);
    }

    end = high_resolution_clock::now();

    cout << "\nСортировка выбором:\n";
    for (int i = 0; i < N; i++)
    {
        cout << D[i] << " ";
    }

    cout << "\nВремя: "
        << duration_cast<nanoseconds>(end - start).count()
        << " ns\n";


    // быстрая сортировка
    start = high_resolution_clock::now();

    quickSort(E, 0, N - 1);

    end = high_resolution_clock::now();

    cout << "\nБыстрая сортировка:\n";
    for (int i = 0; i < N; i++)
    {
        cout << E[i] << " ";
    }

    cout << "\nВремя: "
        << duration_cast<nanoseconds>(end - start).count()
        << " ns\n";


    delete[] A;
    delete[] B;
    delete[] C;
    delete[] D;
    delete[] E;

    return 0;
}