#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_09_2B/lab_09_2B.cpp"



using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestMethod1)
        {
            Student* students = new Student[3];

            students[0].prizv = "Shevchenko";
            students[0].spec = KN;
            students[0].program = 5;

            
            students[1].prizv = "Petrenko";
            students[1].spec = IM;
            students[1].nummethtod = 4;

            
            students[2].prizv = "Kovalenko";
            students[2].spec = ME;
            students[2].pedagogy = 3;

            
            int result = BinSearch(students, 3, "Petrenko", 4);

            Assert::AreEqual(1, result, L"Студент Petrenko не знайдений на позиції 1");

            delete[] students;
        }
    };
}



