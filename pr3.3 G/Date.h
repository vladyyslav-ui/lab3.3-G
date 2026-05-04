#pragma once
#include "Object.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Date : public Object
{
private:
    unsigned int year;
    unsigned int month;
    unsigned int day;

    bool isLeapYearCheck(unsigned int y) const;
    int daysInMonth(unsigned int y, unsigned int m) const;

    int toJDN() const;
    void fromJDN(int jdn);

public:
    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }

    void setYear(unsigned int y);
    void setMonth(unsigned int m);
    void setDay(unsigned int d);

    void Init(unsigned int y, unsigned int m, unsigned int d);
    void Init(string dateStr); 
    void Read();
    void Display() const;
    string toString() const;

    Date();
    Date(unsigned int y, unsigned int m, unsigned int d);
    Date(string dateStr);
    Date(const Date& d);
    ~Date();

    bool isLeapYear() const;

    Date& operator=(const Date& d);
    operator string() const;
    Date& operator++();    
    Date& operator--();    
    Date operator++(int); 
    Date operator--(int); 
   
    friend Date operator+(const Date& d, int days);
    friend Date operator+(int days, const Date& d);
    friend Date operator-(const Date& d, int days);
    friend int operator-(const Date& d1, const Date& d2); 

    friend bool operator==(const Date& d1, const Date& d2);
    friend bool operator<(const Date& d1, const Date& d2);
    friend bool operator>(const Date& d1, const Date& d2);

    friend ostream& operator<<(ostream& out, const Date& d);
    friend istream& operator>>(istream& in, Date& d);
};