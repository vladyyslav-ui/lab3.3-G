#include "Account.h"

void Account::setOwnerSurname(string s) {
    if (s.empty()) ownerSurname = "Unknown";
    else ownerSurname = s;
}
void Account::setAccountNumber(string n) {
    if (n.empty()) accountNumber = "0000";
    else accountNumber = n;
}
void Account::setInterestRate(double r) {
    if (r >= 0) interestRate = r;
    else interestRate = 0.0;
}
void Account::setBalanceUAH(double b) {
    if (b >= 0) balanceUAH = b;
    else balanceUAH = 0.0;
}

void Account::Init(unsigned int y, unsigned int m, unsigned int d, string surname, string accNum, double rate, double balance) {
    Date::Init(y, m, d);
    setOwnerSurname(surname);
    setAccountNumber(accNum);
    setInterestRate(rate);
    setBalanceUAH(balance);
}

Account::Account() : Date() {
    Init(2000, 1, 1, "Unknown", "0000", 0.0, 0.0);
}

Account::Account(unsigned int y, unsigned int m, unsigned int d, string surname, string accNum, double rate, double balance) : Date(y, m, d) {
    Init(y, m, d, surname, accNum, rate, balance);
}

Account::Account(const Account& a) : Date(a) {
    Init(a.getYear(), a.getMonth(), a.getDay(), a.ownerSurname, a.accountNumber, a.interestRate, a.balanceUAH);
}

Account::~Account() {}

void Account::Read() {
    cout << "\n--- Введення даних рахунку ---" << endl;
    Date::Read();
    string surname, accNum;
    double rate, bal;
    cout << "Прізвище власника: "; cin >> surname;
    cout << "Номер рахунку: "; cin >> accNum;
    cout << "Відсоток: "; cin >> rate;
    cout << "Сума (грн): "; cin >> bal;

    setOwnerSurname(surname);
    setAccountNumber(accNum);
    setInterestRate(rate);
    setBalanceUAH(bal);
}

string Account::toString() const {
    stringstream ss;
    ss << "Рахунок № " << accountNumber << " | Власник: " << ownerSurname << "\n";
    ss << "Дата відкриття: " << Date::toString() << "\n";
    ss << "Відсоток: " << interestRate << "% | Баланс: " << fixed << setprecision(2) << balanceUAH << " грн";
    return ss.str();
}

void Account::Display() const {
    cout << toString() << endl;
}

Account::operator string() const { return toString(); }

Account& Account::operator=(const Account& a) {
    if (this != &a) {
        Date::operator=(a);
        setOwnerSurname(a.ownerSurname);
        setAccountNumber(a.accountNumber);
        setInterestRate(a.interestRate);
        setBalanceUAH(a.balanceUAH);
    }
    return *this;
}

Account& Account::operator++() { balanceUAH++; return *this; }
Account& Account::operator--() { if (balanceUAH >= 1) balanceUAH--; return *this; }

Account Account::operator++(int) {
    Account temp(*this);
    ++(*this);
    return temp;
}

Account Account::operator--(int) {
    Account temp(*this);
    --(*this);
    return temp;
}

Account& Account::operator+=(double amount) {
    deposit(amount);
    return *this;
}

Account& Account::operator-=(double amount) {
    withdraw(amount);
    return *this;
}

void Account::changeOwner(string newOwner) { setOwnerSurname(newOwner); }

bool Account::withdraw(double amount) {
    if (amount <= balanceUAH && amount > 0) {
        balanceUAH -= amount;
        return true;
    }
    return false;
}

void Account::deposit(double amount) {
    if (amount > 0) balanceUAH += amount;
}

double Account::calculateInterest() const {
    return balanceUAH * (interestRate / 100.0);
}

double Account::toUSD(double exchangeRate) const { return balanceUAH / exchangeRate; }
double Account::toEUR(double exchangeRate) const { return balanceUAH / exchangeRate; }

void Account::updateInterestBasedOnDaysPassed(const Date& currentDate) {
    int days = currentDate - *this;
    interestRate += (days * 0.01);
}

string Account::amountToWords() const {
    long long intPart = floor(balanceUAH);
    int fracPart = round((balanceUAH - intPart) * 100);

    if (intPart == 0) return "нуль грн. " + to_string(fracPart) + " коп.";

    string ones[] = { "", "одна", "дві", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять" };
    string ones_m[] = { "", "один", "два", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять" };
    string teens[] = { "десять", "одинадцять", "дванадцять", "тринадцять", "чотирнадцять", "п'ятнадцять", "шістнадцять", "сімнадцять", "вісімнадцять", "дев'ятнадцять" };
    string tens[] = { "", "", "двадцять", "тридцять", "сорок", "п'ятдесят", "шістдесят", "сімдесят", "вісімдесят", "дев'яносто" };
    string hundreds[] = { "", "сто", "двісті", "триста", "чотириста", "п'ятсот", "шістсот", "сімсот", "вісімсот", "дев'ятсот" };

    auto convertGroup = [&](int n, bool isFemale) {
        string res = "";
        if (n > 99) { res += hundreds[n / 100] + " "; n %= 100; }
        if (n > 9 && n < 20) { res += teens[n - 10] + " "; }
        else {
            if (n > 19) { res += tens[n / 10] + " "; n %= 10; }
            if (n > 0) res += (isFemale ? ones[n] : ones_m[n]) + " ";
        }
        return res;
        };

    string result = "";
    int thousands = (intPart / 1000) % 1000;
    int units = intPart % 1000;

    if (thousands > 0) {
        result += convertGroup(thousands, true);
        int lastDigit = thousands % 10;
        int lastTwo = thousands % 100;
        if (lastTwo >= 11 && lastTwo <= 19) result += "тисяч ";
        else if (lastDigit == 1) result += "тисяча ";
        else if (lastDigit >= 2 && lastDigit <= 4) result += "тисячі ";
        else result += "тисяч ";
    }

    if (units > 0) {
        result += convertGroup(units, true);
    }

    result += "грн. " + to_string(fracPart) + " коп.";
    return result;
}

ostream& operator<<(ostream& out, const Account& a) {
    out << a.toString();
    return out;
}

istream& operator>>(istream& in, Account& a) {
    string surname, accNum;
    double rate, bal;
    Date tempDate;

    cout << "Введіть дату (YYYY.MM.DD): ";
    in >> tempDate;
    cout << "Прізвище: "; in >> surname;
    cout << "Номер: "; in >> accNum;
    cout << "Відсоток: "; in >> rate;
    cout << "Баланс: "; in >> bal;

    a.Init(tempDate.getYear(), tempDate.getMonth(), tempDate.getDay(), surname, accNum, rate, bal);
    return in;
}