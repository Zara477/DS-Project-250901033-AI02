
#include <iostream>
#include <fstream>
#include <string>
#include <random>
using namespace std;

int main()
{
    // Create CSV file
    ofstream file("data/atm_data.csv");

    if (!file.is_open())
    {
        cout << "Error creating dataset file!" << endl;
        return 1;
    }

    // CSV column headings
    file << "atm_id,branch_zone,cash_balance,tx_amount,status\n";

    // Random number generator
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> balance(1000, 100000);
    uniform_int_distribution<int> transaction(500, 20000);
    uniform_int_distribution<int> zone(1, 4);
    uniform_int_distribution<int> status(1, 3);

    string zones[] = {
        "North",
        "South",
        "East",
        "West"
    };

    string statuses[] = {
        "Active",
        "Low_Cash",
        "Refill_Required"
    };

    // Generate 100,000 records
    for (int i = 1; i <= 100000; i++)
    {
        int cash = balance(gen);
        int tx = transaction(gen);

        string currentStatus;

        if (cash < 5000)
            currentStatus = "Refill_Required";
        else if (cash < 15000)
            currentStatus = "Low_Cash";
        else
            currentStatus = "Active";

        file << i << ","
             << zones[zone(gen) - 1] << ","
             << cash << ","
             << tx << ","
             << currentStatus << "\n";
    }

    file.close();

    cout << "Dataset generated successfully!" << endl;
    cout << "Total records: 100000" << endl;

    return 0;
}
