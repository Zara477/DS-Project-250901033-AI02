
#include <iostream>
#include <vector>
#include "ATMRecord.h"
#include "DataLoader.h"

using namespace std;

int main()
{
    cout << "====================================" << endl;
    cout << "     ATM CASH MANAGEMENT SYSTEM" << endl;
    cout << "====================================" << endl;

    vector<ATMRecord> atmRecords;

    cout << "\nLoading ATM dataset..." << endl;

    bool loaded = loadATMData("data/atm_data.csv",
                              atmRecords);

    if (!loaded)
    {
        cout << "Dataset is not available yet." << endl;
    }

    cout << "\n1. ATM Monitoring";
    cout << "\n2. Transaction History";
    cout << "\n3. Refill Management";
    cout << "\n4. ATM Search";
    cout << "\n5. Performance Analysis";
    cout << "\n6. Exit";

    cout << "\n\nProject foundation initialized!"
         << endl;

    return 0;
}
