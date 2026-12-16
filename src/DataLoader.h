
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

    string line;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string value;

        ATMRecord atm;

        try
        {
            getline(ss, value, ',');
            atm.atm_id = stoi(value);

            getline(ss, atm.branch_zone, ',');

            getline(ss, value, ',');
            atm.cash_balance = stod(value);

            getline(ss, value, ',');
            atm.tx_amount = stod(value);

            getline(ss, atm.status, ',');

            records.push_back(atm);
        }
        catch (...)
        {
            cout << "Warning: Invalid CSV record skipped."
                 << endl;
        }
    }

    file.close();

    cout << "Dataset loaded successfully!" << endl;
    cout << "Total records loaded: "
         << records.size() << endl;

    return true;
}

#endif
