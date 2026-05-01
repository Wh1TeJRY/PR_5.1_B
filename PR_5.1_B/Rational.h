#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>

class Rational {
private:
    int a; 
    int b; 

    // Reduce and GCD implemented inline so the header is self-contained
    void Reduce() {
        if (b == 0) throw std::runtime_error("Denominator is zero!");
        if (b < 0) { a = -a; b = -b; }
        int x = std::abs(a), y = std::abs(b);
        while (y) {
            x %= y;
            std::swap(x, y);
        }
        int common = x;
        a /= common;
        b /= common;
    }

    static int GCD(int x, int y) {
        x = std::abs(x); y = std::abs(y);
        while (y) {
            x %= y;
            std::swap(x, y);
        }
        return x;
    }

public:
    // Конструктори
    Rational();
    //Rational(int numerator, int denominator);
    Rational(const Rational& other);

    // Методи доступу (Getters/Setters)
    int getA() const { return a; }
    int getB() const { return b; }
    void setA(int value);
    void setB(int value);

    // Обов'язкові методи
    bool Init(int numerator, int denominator) {
        if (denominator == 0) return false;
        a = numerator;
        b = denominator;
        Reduce();
        return true;
    }
    void Read();
    void Display() const;
    // toString and value are provided as inline implementations below

    // Provide small, inline implementations for frequently-used methods
    // so that header-only use (e.g. in unit tests) links correctly.
    inline Rational(int numerator, int denominator) {
        if (!Init(numerator, denominator))
            throw std::invalid_argument("Denominator cannot be zero");
    }

    inline std::string toString() const {
        return std::to_string(a) + " / " + std::to_string(b);
    }

    inline double value() const { return 1.0 * a / b; }

    // Перевантаження операторів (Унарні - методи класу)
    Rational& operator = (const Rational& other);
    Rational& operator ++ ();    // префіксний
    Rational operator ++ (int);  // постфіксний
    Rational& operator -- ();    // префіксний
    Rational operator -- (int);  // постфіксний

    // Бінарні оператори (Дружні функції)
    friend Rational operator + (const Rational& l, const Rational& r);
    friend Rational operator - (const Rational& l, const Rational& r);
    friend Rational operator * (const Rational& l, const Rational& r);
    friend Rational operator + (const Rational& l, const Rational& r) {
        return Rational(l.a * r.b + r.a * l.b, l.b * r.b);
    }
    friend Rational operator - (const Rational& l, const Rational& r) {
        return Rational(l.a * r.b - r.a * l.b, l.b * r.b);
    }
    friend Rational operator * (const Rational& l, const Rational& r) {
        return Rational(l.a * r.a, l.b * r.b);
    }

    // Введення/виведення
    friend std::ostream& operator << (std::ostream& out, const Rational& r);
    friend std::istream& operator >> (std::istream& in, Rational& r);
};