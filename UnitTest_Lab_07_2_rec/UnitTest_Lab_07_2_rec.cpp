#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07_2_rec/Lab_07_2_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab072rec
{
	TEST_CLASS(UnitTestLab072rec)
	{
	public:

		TEST_METHOD(TestSearchMinEvenRows_BasicCase)
		{
			// Тестування базового випадку з кількома парними рядками
			int k = 4, N = 3;
			int** a = new int* [k];
			for (int i = 0; i < k; i++)
				a[i] = new int[N];

			// Рядок 0 (парний): 10, 20, 15 -> max = 20
			a[0][0] = 10; a[0][1] = 20; a[0][2] = 15;

			// Рядок 1 (непарний): ігнорується
			a[1][0] = 30; a[1][1] = 40; a[1][2] = 50;

			// Рядок 2 (парний): 5, 12, 8 -> max = 12
			a[2][0] = 5; a[2][1] = 12; a[2][2] = 8;

			// Рядок 3 (непарний): ігнорується
			a[3][0] = 60; a[3][1] = 70; a[3][2] = 80;

			int minEven;
			int found = 0;

			SearchMinEvenRows(a, k, N, 0, minEven, found);

			// Очікуємо min(20, 12) = 12
			Assert::AreEqual(1, found);
			Assert::AreEqual(12, minEven);

			// Очищення пам'яті
			for (int i = 0; i < k; i++)
				delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(TestFindMaxInRow_Recursive)
		{
			// Тестування рекурсивного пошуку максимуму в рядку
			int k = 1, N = 5;
			int** a = new int* [k];
			a[0] = new int[N];

			// Рядок 0: 7, 15, 3, 22, 9 -> max = 22
			a[0][0] = 7;
			a[0][1] = 15;
			a[0][2] = 3;
			a[0][3] = 22;
			a[0][4] = 9;

			int maxVal = a[0][0];
			FindMaxInRow(a, 0, N, 0, maxVal);

			// Очікуємо максимум = 22
			Assert::AreEqual(22, maxVal);

			// Очищення пам'яті
			delete[] a[0];
			delete[] a;
		}
	};
}