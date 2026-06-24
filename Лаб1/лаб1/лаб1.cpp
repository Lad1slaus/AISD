// лаб1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <ctime>
#include <iomanip>
using namespace std;

long long chislaFiRekurs(int n) {
	if (n == 1 || n == 2) return 1;
	return chislaFiRekurs(n - 1) + chislaFiRekurs(n - 2);
}
long long chislaFiCicl(int n) {
	int a = 0, b = 1, c = 0;	
	for (long long i = 0; i < n-1; i++) {
		c = a + b;
		a = b;
		b = c;
	}
	return c;
}

int main()
{
	setlocale(LC_ALL, "ru");
	cout << "Введите номер числа N" << endl;
	int n;
	cin >> n;
	cout << fixed << setprecision(10);

	clock_t start_chislaFiRekurs = clock();
	cout << n << " - Число фибоначчи рекурсия:" << chislaFiRekurs(n) << endl;
	clock_t end_chislaFiRekurs = clock();
	double time1 = (double)(end_chislaFiRekurs - start_chislaFiRekurs) / CLOCKS_PER_SEC;
	cout << "Время: " << time1 << endl;

	clock_t start_chislaFiCicl = clock();                  
	cout << n << "- число Фибоначчи цикл: " << chislaFiCicl(n) << endl;
	clock_t end_foo2 = clock();                     
	double time2 = (double)(end_foo2 - start_chislaFiCicl) / CLOCKS_PER_SEC;
	cout << "Время: " << time2 << endl;

	if (time1 > time2)
	{
		cout << "Рекурсия медленнее" << endl;
	}
	else if (time1 == time2)
	{
		cout << "Скорость одинакова" << endl;
	}
     else {
	cout << "Цикл медленнее" << endl;
}



	return 0;

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
