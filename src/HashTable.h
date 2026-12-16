
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "ATMRecord.h"
#include <iostream>
#include <vector>
using namespace std;

class HashTable
{
private:

    static const int TABLE_SIZE = 1009;

    vector<ATMRecord> table[TABLE_SIZE];
    int count;

    int hashFunction(int id) const
    {
        return (id % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
    }

public:

    HashTable()
    {
        count = 0;
    }

    // Insert a new ATM record
    bool insert(const ATMRecord& atm)
    {
        int index = hashFunction(atm.atm_id);

        // Prevent duplicate ATM IDs
        for (const ATMRecord& record : table[index])
        {
            if (record.atm_id == atm.atm_id)
                return false;
        }

        table[index].push_back(atm);
        count++;

        return true;
    }

    // Search by ATM ID
    bool search(int id, ATMRecord& result) const
    {
        int index = hashFunction(id);

        for (const ATMRecord& record : table[index])
        {
            if (record.atm_id == id)
            {
                result = record;
                return true;
            }
        }

        return false;
    }

    // Delete an ATM record
    bool remove(int id)
    {
        int index = hashFunction(id);

        for (int i = 0;
             i < static_cast<int>(table[index].size());
             i++)
        {
            if (table[index][i].atm_id == id)
            {
                table[index].erase(table[index].begin() + i);
                count--;

                return true;
            }
        }

        return false;
    }

    
bool updateCashBalance(int id, double newBalance)
{
    int index = hashFunction(id);

    for (ATMRecord& record : table[index])
    {
        if (record.atm_id == id)
        {
            record.cash_balance = newBalance;

            if (newBalance < 5000)
                record.status = "Refill_Required";
            else if (newBalance < 15000)
                record.status = "Low_Cash";
            else
                record.status = "Active";

            return true;
        }
    }

    return false;
}

    void display() const
    {
        cout << "\nHASH TABLE RECORDS\n";

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            for (const ATMRecord& record : table[i])
            {
                cout << "Bucket: " << i
                     << " | ATM ID: " << record.atm_id
                     << " | Cash: " << record.cash_balance
                     << " | Zone: " << record.branch_zone
                     << endl;
            }
        }
    }

    int size() const
    {
        return count;
    }

    bool isEmpty() const
    {
        return count == 0;
    }
};

#endif
