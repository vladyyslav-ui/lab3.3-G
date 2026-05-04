#pragma once
#include "Date.h"
#include <cmath>
#include <iomanip>

class Account : public Date
{
private:
    string ownerSurname;
    string accountNumber;
    double interestRate;
    double balanceUAH;

public:
    string getOwnerSurname() const { return ownerSurname; }
    string getAccountNumber() const { return accountNumber; }
    double getInterestRate() const { return interestRate; }
    double getBalanceUAH() const { return balanceUAH; }

    void setOwnerSurname(string s);
    void setAccountNumber(string n);
    void setInterestRate(double r);
    void setBalanceUAH(double b);

    void Init(unsigned int y, unsigned int m, unsigned int d, string surname, string accNum, double rate, double balance);
    void Read();
    void Display() const;
    string toString() const;

    Account();
    Account(unsigned int y, unsigned int m, unsigned int d, string surname, string accNum, double rate, double balance);
    Account(const Account& a);
    ~Account();

    void changeOwner(string newOwner);
    bool withdraw(double amount);
    void deposit(double amount);
    double calculateInterest() const;
    double toUSD(double exchangeRate) const;
    double toEUR(double exchangeRate) const;
    string amountToWords() const;
    void updateInterestBasedOnDaysPassed(const Date& currentDate);

    Account& operator=(const Account& a);
    operator string() const;

    Account& operator++();
    Account& operator--();
    Account operator++(int);
    Account operator--(int);

    Account& operator+=(double amount); 
    Account& operator-=(double amount); 

    friend ostream& operator<<(ostream& out, const Account& a);
    friend istream& operator>>(istream& in, Account& a);
};