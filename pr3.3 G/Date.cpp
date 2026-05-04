#include "Date.h"

// Допоміжна математика для дат
int Date::toJDN() const {
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    return day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

void Date::fromJDN(int jdn) {
    int a = jdn + 32044;
    int b = (4 * a + 3) / 146097;
    int c = a - (146097 * b) / 4;
    int d = (4 * c + 3) / 1461;
    int e = c - (1461 * d) / 4;
    int m = (5 * e + 2) / 153;

    day = e - (153 * m + 2) / 5 + 1;
    month = m + 3 - 12 * (m / 10);
    year = b * 100 + d - 4800 + (m / 10);
}

bool Date::isLeapYearCheck(unsigned int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(unsigned int y, unsigned int m) const {
    if (m == 2) return isLeapYearCheck(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

bool Date::isLeapYear() const {
    return isLeapYearCheck(year);
}

void Date::setYear(unsigned int y) { year = y; }
void Date::setMonth(unsigned int m) {
    if (m >= 1 && m <= 12) month = m;
    else month = 1;
}
void Date::setDay(unsigned int d) {
    int maxDays = daysInMonth(year, month);
    if (d >= 1 && d <= (unsigned int)maxDays) day = d;
    else day = 1;
}

void Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    setYear(y);
    setMonth(m);
    setDay(d); 
}

void Date::Init(string dateStr) {
    unsigned int y = 2000, m = 1, d = 1;
    char dot1, dot2;
    stringstream ss(dateStr);
    ss >> y >> dot1 >> m >> dot2 >> d;
    if (dot1 == '.' && dot2 == '.') {
        Init(y, m, d);
    }
    else {
        Init(2000, 1, 1);
    }
}

Date::Date() { Init(2000, 1, 1); }
Date::Date(unsigned int y, unsigned int m, unsigned int d) { Init(y, m, d); }
Date::Date(string dateStr) { Init(dateStr); }
Date::Date(const Date& d) { Init(d.year, d.month, d.day); }
Date::~Date() {}

void Date::Read() {
    unsigned int y, m, d;
    cout << "Рік: "; cin >> y;
    cout << "Місяць: "; cin >> m;
    cout << "День: "; cin >> d;
    Init(y, m, d);
}

string Date::toString() const {
    stringstream ss;
    if (year < 1000) ss << "0";
    ss << year << ".";
    if (month < 10) ss << "0";
    ss << month << ".";
    if (day < 10) ss << "0";
    ss << day;
    return ss.str();
}

void Date::Display() const { cout << toString() << endl; }

Date::operator string() const { return toString(); }

Date& Date::operator=(const Date& d) {
    if (this != &d) Init(d.year, d.month, d.day);
    return *this;
}

Date& Date::operator++() {
    fromJDN(toJDN() + 1);
    return *this;
}
Date& Date::operator--() {
    fromJDN(toJDN() - 1);
    return *this;
}

Date Date::operator++(int) {
    Date temp(*this);
    ++(*this);
    return temp;
}

Date Date::operator--(int) {
    Date temp(*this);
    --(*this);
    return temp;
}

Date operator+(const Date& d, int days) {
    Date res = d;
    res.fromJDN(res.toJDN() + days);
    return res;
}

Date operator+(int days, const Date& d) { return d + days; }

Date operator-(const Date& d, int days) {
    Date res = d;
    res.fromJDN(res.toJDN() - days);
    return res;
}

int operator-(const Date& d1, const Date& d2) {
    return abs(d1.toJDN() - d2.toJDN());
}

bool operator==(const Date& d1, const Date& d2) { return d1.toJDN() == d2.toJDN(); }
bool operator<(const Date& d1, const Date& d2) { return d1.toJDN() < d2.toJDN(); }
bool operator>(const Date& d1, const Date& d2) { return d1.toJDN() > d2.toJDN(); }

ostream& operator<<(ostream& out, const Date& d) {
    out << d.toString();
    return out;
}

istream& operator>>(istream& in, Date& d) {
    string dateStr;
    in >> dateStr;
    d.Init(dateStr);
    return in;
}