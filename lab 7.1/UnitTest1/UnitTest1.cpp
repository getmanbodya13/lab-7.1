#include "pch.h"
#include "CppUnitTest.h"
#include "..\lab 7.1\lab 7.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestMethod1)
        {
            const int rowCount = 2;
            const int colCount = 3;

            int** p = new int* [rowCount];
            for (int i = 0; i < rowCount; i++)
                p[i] = new int[colCount];

            p[0][0] = 9;  
            p[0][1] = -6; 
            p[0][2] = 4;
            p[1][0] = 0; 
            p[1][1] = 12;
            p[1][2] = -3;

            int S = 0;
            int k = 0;
            Calc(p, rowCount, colCount, S, k);

            int expectedS = 9 + 0 + 12;
            int expectedK = 3;

            Assert::AreEqual(expectedS, S);
            Assert::AreEqual(expectedK, k);

            for (int i = 0; i < rowCount; i++)
                delete[] p[i];
            delete[] p;
        }
    };
}