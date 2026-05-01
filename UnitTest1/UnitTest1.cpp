#include "pch.h"
#include "CppUnitTest.h"
#include "../PR_5.1_B/Rational.h" 
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		// Тест ініціалізації та автоматичного скорочення
		TEST_METHOD(TestConstructorAndReduction)
		{
			Rational r(4, 8);
			// Очікуємо, що 4/8 перетвориться на 1/2
			Assert::AreEqual(1, r.getA());
			Assert::AreEqual(2, r.getB());
		}

		// Тест методу value()
		TEST_METHOD(TestValueMethod)
		{
			Rational r(1, 2);
			double expected = 0.5;
			Assert::AreEqual(expected, r.value());
		}

		// Тест операції додавання
		TEST_METHOD(TestAddition)
		{
			Rational r1(1, 2);
			Rational r2(1, 4);
			Rational sum = r1 + r2; // 1/2 + 1/4 = 3/4

			Assert::AreEqual(3, sum.getA());
			Assert::AreEqual(4, sum.getB());
		}

		// Тест обробки від'ємних знаменників
		TEST_METHOD(TestNegativeDenominator)
		{
			Rational r(1, -2);
			// Очікуємо, що знак перейде до чисельника: -1/2
			Assert::AreEqual(-1, r.getA());
			Assert::AreEqual(2, r.getB());
		}

		// Тест на викидання винятку при знаменнику 0
		TEST_METHOD(TestZeroDenominatorException)
		{
			auto func = [] { Rational r(1, 0); };
			Assert::ExpectException<std::invalid_argument>(func);
		}

		// Тест методу toString
		TEST_METHOD(TestToString)
		{
			Rational r(3, 5);
			std::string expected = "3 / 5";
			Assert::AreEqual(expected, r.toString());
		}
	};
}