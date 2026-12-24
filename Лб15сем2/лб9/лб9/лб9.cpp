
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <windows.h>

using namespace std;

// ограничения размеров
const int MAXN = 20;
const int MAXPOP = 1000;
const int MAXKIDS = 1000;
const int PENALTY = 1000000;

// граф: число городов, матрица дорог, названия
int n = 0;
int g[MAXN][MAXN];
char names[MAXN][32];

// популяция, длины маршрутов, индексы для сортировки
int pop[MAXPOP + MAXKIDS][MAXN];
int fit[MAXPOP + MAXKIDS];
int idx[MAXPOP + MAXKIDS];
int tmp[MAXPOP][MAXN];
int tmpFit[MAXPOP];

// копирование названия города
void copyName(char* dst, const char* src)
{
    int i = 0;
    while (src[i] != 0 && i < 31)
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = 0;
}

// добавление города
bool addCity(const char* name)
{
    if (n >= MAXN)
        return false;

    copyName(names[n], name);

    for (int i = 0; i <= n; i++)
    {
        g[n][i] = 0;
        g[i][n] = 0;
    }

    n++;
    return true;
}

// удаление города
bool removeCity(int c)
{
    if (c < 0 || c >= n)
        return false;

    for (int i = c; i < n - 1; i++)
        copyName(names[i], names[i + 1]);

    for (int i = c; i < n - 1; i++)
        for (int j = 0; j < n; j++)
            g[i][j] = g[i + 1][j];

    for (int j = c; j < n - 1; j++)
        for (int i = 0; i < n - 1; i++)
            g[i][j] = g[i][j + 1];

    n--;
    return true;
}

// добавление дороги
bool addRoad(int a, int b, int w)
{
    if (a < 0 || b < 0 || a >= n || b >= n || a == b || w <= 0)
        return false;

    g[a][b] = w;
    return true;
}

// удаление дороги
bool removeRoad(int a, int b)
{
    if (a < 0 || b < 0 || a >= n || b >= n || a == b)
        return false;

    g[a][b] = 0;
    return true;
}

// начальный граф из 8 белорусских городов
void initGraph()
{
    const char* cityNames[8] = {
        "Минск",
        "Брест",
        "Гродно",
        "Витебск",
        "Могилёв",
        "Гомель",
        "Барановичи",
        "Пинск"
    };

    int m[8][8] = {
        {0, 12, 18, 15, 10, 20, 14, 16},
        {13, 0, 11, 0, 0, 17, 5, 8},
        {19, 12, 0, 0, 0, 0, 10, 14},
        {16, 0, 0, 0, 9, 18, 0, 0},
        {11, 0, 0, 10, 0, 12, 0, 0},
        {21, 18, 0, 19, 13, 0, 0, 0},
        {15, 6, 11, 0, 0, 0, 0, 7},
        {17, 9, 15, 0, 0, 0, 8, 0}
    };

    for (int i = 0; i < 8; i++)
        addCity(cityNames[i]);

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (m[i][j] > 0)
                addRoad(i, j, m[i][j]);
}

// вывод графа
void printGraph()
{
    cout << "\nГорода:\n";

    for (int i = 0; i < n; i++)
        cout << i + 1 << " - " << names[i] << "\n";

    cout << "\nДороги (из -> в : длина):\n";

    int cnt = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (g[i][j] > 0)
            {
                cout << i + 1 << " -> " << j + 1 << " : " << g[i][j] << "\n";
                cnt++;
            }

    if (cnt == 0)
        cout << "Дорог нет\n";

    cout << "\nМатрица смежности (0 - дороги нет):\n    ";

    for (int j = 0; j < n; j++)
    {
        if (j + 1 < 10)
            cout << " ";

        cout << j + 1 << " ";
    }

    cout << "\n";

    for (int i = 0; i < n; i++)
    {
        if (i + 1 < 10)
            cout << " ";

        cout << i + 1 << "  ";

        for (int j = 0; j < n; j++)
        {
            if (g[i][j] < 10)
                cout << " ";

            cout << g[i][j] << " ";
        }

        cout << "\n";
    }
}

// ввод числа с проверкой
int readInt(const char* prompt, int lo, int hi)
{
    int v;

    while (true)
    {
        cout << prompt << " [" << lo << ".." << hi << "]: ";

        if (cin >> v && v >= lo && v <= hi)
            return v;

        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Некорректный ввод\n";
    }
}

// длина маршрута с учетом возврата в начало
int routeLength(const int* r)
{
    int s = 0;

    for (int i = 0; i < n; i++)
    {
        int w = g[r[i]][r[(i + 1) % n]];

        if (w == 0)
            s += PENALTY;
        else
            s += w;
    }

    return s;
}

// случайный маршрут
void randomRoute(int* r)
{
    for (int i = 0; i < n; i++)
        r[i] = i;

    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int t = r[i];
        r[i] = r[j];
        r[j] = t;
    }
}

// скрещивание двух родителей
void crossover(const int* p1, const int* p2, int* c)
{
    int l = rand() % n;
    int r = rand() % n;

    if (l > r)
    {
        int t = l;
        l = r;
        r = t;
    }

    bool used[MAXN];

    for (int i = 0; i < n; i++)
        used[i] = false;

    for (int i = l; i <= r; i++)
    {
        c[i] = p1[i];
        used[p1[i]] = true;
    }

    int pos = (r + 1) % n;

    for (int k = 0; k < n; k++)
    {
        int city = p2[(r + 1 + k) % n];

        if (!used[city])
        {
            c[pos] = city;
            pos = (pos + 1) % n;
        }
    }
}

// мутация обменом двух городов
void mutate(int* c, int percent)
{
    if (rand() % 100 < percent)
    {
        int i = rand() % n;
        int j = rand() % n;

        int t = c[i];
        c[i] = c[j];
        c[j] = t;
    }
}

// выбор родителя из двух случайных
int tournament(int size)
{
    int a = rand() % size;
    int b = rand() % size;

    return fit[a] <= fit[b] ? a : b;
}

// сортировка индексов по длине маршрута
void sortIdx(int total)
{
    for (int i = 0; i < total; i++)
        idx[i] = i;

    int gap = total / 2;

    while (gap > 0)
    {
        for (int i = gap; i < total; i++)
        {
            int t = idx[i];
            int j = i;

            while (j >= gap && fit[idx[j - gap]] > fit[t])
            {
                idx[j] = idx[j - gap];
                j -= gap;
            }

            idx[j] = t;
        }

        gap /= 2;
    }
}

// оставить лучших особей
void keepBest(int total, int size)
{
    sortIdx(total);

    for (int i = 0; i < size; i++)
    {
        for (int k = 0; k < n; k++)
            tmp[i][k] = pop[idx[i]][k];

        tmpFit[i] = fit[idx[i]];
    }

    for (int i = 0; i < size; i++)
    {
        for (int k = 0; k < n; k++)
            pop[i][k] = tmp[i][k];

        fit[i] = tmpFit[i];
    }
}

// вывод лучшего маршрута популяции
void printBest(int number)
{
    cout << "Популяция " << number
        << " | Длина: " << fit[0]
        << " | Маршрут: ";

    for (int i = 0; i < n; i++)
        cout << names[pop[0][i]] << " -> ";

    cout << names[pop[0][0]];

    if (fit[0] >= PENALTY)
        cout << " (маршрут неполный: часть дорог отсутствует)";

    cout << "\n";
}

// генетический алгоритм
void runGA()
{
    if (n < 3)
    {
        cout << "Нужно минимум 3 города\n";
        return;
    }

    int rec = n * 10;

    if (rec > MAXPOP)
        rec = MAXPOP;

    cout << "\nРекомендуемый размер популяции для "
        << n << " городов: " << rec << "\n";

    int size = readInt("Изначальный размер популяции", 2, MAXPOP);

    int kids = readInt(
        "Количество потомков при скрещивании (чётное)",
        2,
        MAXKIDS
    );

    if (kids % 2 != 0)
    {
        kids++;
        cout << "Количество потомков увеличено до " << kids << "\n";
    }

    if (kids > MAXKIDS)
        kids = MAXKIDS;

    int gens = readInt("Количество эволюций", 1, 100000);

    int percent = readInt("Процент мутаций", 0, 100);

    // начальная популяция
    for (int i = 0; i < size; i++)
    {
        randomRoute(pop[i]);
        fit[i] = routeLength(pop[i]);
    }

    keepBest(size, size);

    cout << "\n";
    printBest(0);

    // цикл эволюций
    for (int e = 1; e <= gens; e++)
    {
        for (int k = 0; k < kids / 2; k++)
        {
            // выбор родителей и создание двух потомков
            int a = tournament(size);
            int b = tournament(size);

            int* c1 = pop[size + 2 * k];
            int* c2 = pop[size + 2 * k + 1];

            crossover(pop[a], pop[b], c1);
            crossover(pop[b], pop[a], c2);

            mutate(c1, percent);
            mutate(c2, percent);

            fit[size + 2 * k] = routeLength(c1);
            fit[size + 2 * k + 1] = routeLength(c2);
        }

        // отбор лучших
        keepBest(size + kids, size);

        printBest(e);
    }

    cout << "\nИтог\n";

    if (fit[0] >= PENALTY)
    {
        cout << "Полный маршрут обхода всех городов не найден\n";
        return;
    }

    cout << "Минимальная длина маршрута: " << fit[0] << "\n";

    cout << "Маршрут: ";

    for (int i = 0; i < n; i++)
        cout << names[pop[0][i]] << " -> ";

    cout << names[pop[0][0]] << "\n";
}

// меню
void menu()
{
    cout << "\n1 - Запустить генетический алгоритм\n";
    cout << "2 - Показать граф\n";
    cout << "3 - Добавить город\n";
    cout << "4 - Удалить город\n";
    cout << "5 - Добавить дорогу\n";
    cout << "6 - Удалить дорогу\n";
    cout << "0 - Выход\n";
}

// главная функция
int main()
{
    setlocale(LC_ALL, "Russian");

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(0));

    initGraph();

    while (true)
    {
        menu();

        int c = readInt("Выбор", 0, 6);

        if (c == 0)
            break;

        if (c == 1)
            runGA();

        else if (c == 2)
            printGraph();

        else if (c == 3)
        {
            char name[32];

            cout << "Название города: ";
            cin >> name;

            if (addCity(name))
                cout << "Город добавлен, номер " << n << "\n";
            else
                cout << "Достигнут максимум городов (" << MAXN << ")\n";
        }

        else if (c == 4)
        {
            if (n == 0)
            {
                cout << "Городов нет\n";
                continue;
            }

            int v = readInt("Номер города", 1, n);

            removeCity(v - 1);

            cout << "Город удалён, номера пересчитаны\n";
        }

        else if (c == 5)
        {
            if (n < 2)
            {
                cout << "Недостаточно городов\n";
                continue;
            }

            int a = readInt("Из города", 1, n);
            int b = readInt("В город", 1, n);
            int w = readInt("Длина дороги", 1, 100000);

            if (addRoad(a - 1, b - 1, w))
                cout << "Дорога добавлена\n";
            else
                cout << "Нельзя добавить дорогу\n";
        }

        else if (c == 6)
        {
            if (n < 2)
            {
                cout << "Недостаточно городов\n";
                continue;
            }

            int a = readInt("Из города", 1, n);
            int b = readInt("В город", 1, n);

            if (removeRoad(a - 1, b - 1))
                cout << "Дорога удалена\n";
            else
                cout << "Нельзя удалить дорогу\n";
        }
    }

    return 0;
}
