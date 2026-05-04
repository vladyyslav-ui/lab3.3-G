#include <iostream>
#include <Windows.h>
#include "Account.h"

#pragma pack(push, 1)
class PackedAccount : public Date {
    string ownerSurname;
    string accountNumber;
    double interestRate;
    double balanceUAH;
};
#pragma pack(pop)

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    cout << "--- Демонстрація розміру об'єктів з #pragma pack(1) і без ---" << endl;
    cout << "Розмір Account (звичайний): " << sizeof(Account) << " байт" << endl;
    cout << "Розмір PackedAccount (з pack(1)): " << sizeof(PackedAccount) << " байт" << endl;
    cout << "-----------------------------------------------------------" << endl;

    cout << "\n1. Створення об'єкта через конструктор ініціалізації:" << endl;
    Account acc1(2023, 1, 1, "Шевченко", "UA12345", 5.0, 1992.28);
    acc1.Display();

    cout << "\n2. Створення через конструктор копіювання:" << endl;
    Account acc2 = acc1;
    acc2.changeOwner("Коваленко");
    cout << acc2 << endl;

    cout << "\n--- Операції з датами (Базовий клас) ---" << endl;
    Date d1(2023, 1, 1);
    Date d2 = d1 + 10; 
    cout << "Дата " << d1 << " + 10 днів = " << d2 << endl;

    Date d3 = d2 - 5;  
    cout << "Дата " << d2 << " - 5 днів = " << d3 << endl;

    cout << "Різниця в днях між " << d2 << " та " << d1 << " = " << (d2 - d1) << " днів" << endl;

    cout << "\n--- Операції з рахунком ---" << endl;
    cout << "Сума прописом (acc1): " << acc1.amountToWords() << endl;

    acc1 += 500.50;
    cout << "Після поповнення (+= 500.50): " << acc1.getBalanceUAH() << " грн" << endl;

    acc1 -= 300.0;  
    cout << "Після зняття (-= 300.00): " << acc1.getBalanceUAH() << " грн" << endl;

    cout << "Нараховані відсотки: " << acc1.calculateInterest() << " грн" << endl;

    Date today(2024, 1, 1);
    cout << "\nОновлення відсотків на дату " << today << ":" << endl;
    acc1.updateInterestBasedOnDaysPassed(today);
    acc1.Display();

    cout << "\n--- Тестування масиву об'єктів ---" << endl;
    Account* accounts = new Account[2];
    accounts[0].Init(2024, 1, 1, "Іваненко", "UA001", 2.5, 1000);
    accounts[1].Init(2024, 2, 2, "Петренко", "UA002", 3.0, 5000);

    for (int i = 0; i < 2; i++) {
        cout << accounts[i] << endl;
    }
    delete[] accounts;

    cout << "\n--- Лічильник об'єктів ---" << endl;
    cout << "Поточна кількість створених об'єктів (Object::Count): " << Object::Count() << endl;

    return 0;
}