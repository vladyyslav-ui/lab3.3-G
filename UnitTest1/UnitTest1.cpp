#include "pch.h"
#include "CppUnitTest.h"
#include "../pr3.3 G/Account.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace AccountTests
{
    TEST_CLASS(AccountTests)
    {
    public:

        TEST_METHOD(TestConstructorAndGetters)
        {
            Account acc(2023, 5, 10, "Shevchenko", "UA12345", 5.0, 1992.28);

            Assert::AreEqual(2023u, acc.getYear());
            Assert::AreEqual(5u, acc.getMonth());
            Assert::AreEqual(10u, acc.getDay());
            Assert::AreEqual(std::string("Shevchenko"), acc.getOwnerSurname());
            Assert::AreEqual(std::string("UA12345"), acc.getAccountNumber());
            Assert::AreEqual(5.0, acc.getInterestRate());
            Assert::AreEqual(1992.28, acc.getBalanceUAH());
        }

        TEST_METHOD(TestDepositAndWithdrawal)
        {
            Account acc(2024, 1, 1, "Ivanov", "UA001", 1.0, 1000.0);

            acc += 500.50; 
            Assert::AreEqual(1500.50, acc.getBalanceUAH());

            acc -= 200.00; 
            Assert::AreEqual(1300.50, acc.getBalanceUAH());
        }

        TEST_METHOD(TestDateDifference)
        {
            Date d1(2024, 1, 1);
            Date d2(2024, 1, 11);

            int diff = d2 - d1; 

            Assert::AreEqual(10, diff); 
        }

        TEST_METHOD(TestPrefixIncrement)
        {
            Account acc(2024, 1, 1, "Petrenko", "UA002", 2.0, 5000.0);

            ++acc; 

            Assert::AreEqual(5001.0, acc.getBalanceUAH());
        }

        TEST_METHOD(TestPostfixIncrement)
        {
            Account acc(2024, 1, 1, "Kovalenko", "UA003", 3.0, 2000.0);

            Account copy = acc++; 

            Assert::AreEqual(2000.0, copy.getBalanceUAH()); 
            Assert::AreEqual(2001.0, acc.getBalanceUAH());
        }
    };
}