#include <cmath>
#ifndef CASH_DISPATCH_H
#define CASH_DISPATCH_H

#include "ATMRecord.h"
#include <iostream>
using namespace std;

class CashDispatch
{
public:

    bool refillATM(ATMRecord& atm, double amount)
    {
        if (!isfinite(amount) || amount <= 0)
        {
            cout << "Invalid dispatch amount.\n";
            return false;
        }

        if (atm.cash_balance + amount > 1000000)
        {
            cout << "Maximum ATM cash capacity exceeded.\n";
            return false;
        }

        atm.cash_balance += amount;

        if (atm.cash_balance < 5000)
            atm.status = "Refill_Required";
        else if (atm.cash_balance < 15000)
            atm.status = "Low_Cash";
        else
            atm.status = "Active";

        cout << "\nCash dispatched successfully!\n";
        cout << "ATM ID: " << atm.atm_id << endl;
        cout << "New Balance: " << atm.cash_balance << endl;
        cout << "New Status: " << atm.status << endl;

        return true;
    }
};

#endif
