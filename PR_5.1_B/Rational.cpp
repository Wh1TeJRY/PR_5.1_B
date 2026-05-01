#include "Rational.h"
#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>

using namespace std;

Rational::Rational() : a(0), b(1) {}

Rational::Rational(const Rational& other) : a(other.a), b(other.b) {}

void Rational::setA(int value) { a = value; Reduce(); }
void Rational::setB(int value) {
    if (value == 0) throw invalid_argument("Zero denominator");
    b = value;
    Reduce();
}

void Rational::Read() {
    int n, d;
    cout << "Введіть чисельник: "; cin >> n;
    do {
        cout << "Введіть знаменник (не 0): "; cin >> d;
    } while (!Init(n, d));
}

void Rational::Display() const {
    cout << toString() << endl;
}

// toString and value are implemented inline in the header.

// Оператори
Rational& Rational::operator = (const Rational& other) {
    if (this != &other) { a = other.a; b = other.b; }
    return *this;
}

// Інкремент/декремент (додавання/віднімання 1)
Rational& Rational::operator ++ () { a += b; return *this; }
Rational Rational::operator ++ (int) { Rational t(*this); a += b; return t; }
Rational& Rational::operator -- () { a -= b; return *this; }
Rational Rational::operator -- (int) { Rational t(*this); a -= b; return t; }

// Бінарні
// Binary operators implemented inline in the header.

ostream& operator << (ostream& out, const Rational& r) {
    out << r.toString();
    return out;
}

istream& operator >> (istream& in, Rational& r) {
    int n, d;
    in >> n >> d;
    if (!r.Init(n, d)) throw invalid_argument("Zero denominator in stream");
    return in;
}