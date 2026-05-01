#include "Rational.h"
#include <iostream>
#include <Windows.h>
using namespace std;

// Структури для перевірки розміру
struct Normal { int a, b; };
#pragma pack(push, 1)
struct Packed { int a, b; };
#pragma pack(pop)

int main() {

	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

    try {
        // 1. Створення різними способами
        Rational r1;               // за замовчуванням
        Rational r2(1, 2);         // ініціалізації
        Rational r3 = r2;          // копіювання

        cout << "r2: " << r2 << " (value: " << r2.value() << ")" << endl;

        // 2. Масив об'єктів
        cout << "\n--- Робота з масивом ---" << endl;
        Rational arr[2];
        for (int i = 0; i < 2; i++) {
            cout << "Елемент [" << i << "]:" << endl;
            arr[i].Read();
        }

        // 3. Арифметика
        Rational sum = r2 + arr[0];
        cout << "\nРезультат " << r2 << " + " << arr[0] << " = " << sum << endl;

        // 4. Інкремент
        cout << "Префіксний ++: " << ++sum << endl;
        cout << "Постфіксний --: " << sum-- << " (після операції: " << sum << ")" << endl;

        // 5. Розмір класу
        cout << "\n--- Розмір класу ---" << endl;
        cout << "Розмір Rational (стандарт): " << sizeof(Normal) << " байт" << endl;
        cout << "Розмір Rational (packed): " << sizeof(Packed) << " байт" << endl;

        // 6. Обробка винятків
        cout << "\n--- Тест помилки ---" << endl;
        Rational error(1, 0);

    }
    catch (const exception& e) {
        cerr << "Помилка: " << e.what() << endl;
    }

    return 0;
}