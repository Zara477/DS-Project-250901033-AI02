
#ifndef ATM_RECORD_H
#define ATM_RECORD_H

#include <string>
using namespace std;

struct ATMRecord
{
    int atm_id;
    string branch_zone;
    double cash_balance;
    double tx_amount;
    string status;
};

#endif
