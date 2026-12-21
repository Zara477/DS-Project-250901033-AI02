
#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include "ATMRecord.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

bool loadATMData(const string& filename,
                 vector<ATMRecord>& records)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Cannot open dataset file!" << endl;
        return false;
    }

    records.clear();

    string line;

    // Skip CSV header
    if (!getline(file, line))
    {
        cout << "Error: Dataset is empty!" << endl;
        return false;
    }

    int invalidRecords = 0;

    while (getline(file, line))
    {
        stringstream ss(line);
        string value;

        ATMRecord atm;

        try
        {
            if (!getline(ss, value, ','))
                throw runtime_error("Invalid ID");

            atm.atm_id = stoi(value);

            if (!getline(ss, atm.branch_zone, ','))
                throw runtime_error("Invalid zone");

            if (!getline(ss, value, ','))
                throw runtime_error("Invalid balance");

            atm.cash_balance = stod(value);

            if (!getline(ss, value, ','))
                throw runtime_error("Invalid transaction");

            atm.tx_amount = stod(value);

            if (!getline(ss, atm.status))
                throw runtime_error("Invalid status");

            records.push_back(atm);
        }
        catch (...)
        {
            invalidRecords++;
        }
    }

    file.close();

    if (records.empty())
    {
        cout << "Error: No valid ATM records found!" << endl;
        return false;
    }

    cout << "Dataset loaded successfully!" << endl;
    cout << "Total records loaded: "
         << records.size() << endl;

    if (invalidRecords > 0)
    {
        cout << "Invalid records skipped: "
             << invalidRecords << endl;
    }

    return true;
}

bool saveATMData(const string& filename,
                 const vector<ATMRecord>& records)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Cannot save dataset!" << endl;
        return false;
    }

    file << "atm_id,branch_zone,cash_balance,tx_amount,status\n";

    for (const ATMRecord& atm : records)
    {
        file << atm.atm_id << ","
             << atm.branch_zone << ","
             << atm.cash_balance << ","
             << atm.tx_amount << ","
             << atm.status << "\n";
    }

    file.close();

    if (file.fail())
    {
        cout << "Error: Failed while writing dataset!" << endl;
        return false;
    }

    return true;
}

#endif
