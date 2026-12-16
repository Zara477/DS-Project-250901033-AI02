
#include <iostream>
#include <fstream>
#include <random>
#include <string>
using namespace std;

int main()
{
    ofstream file("data/atm_data.csv");

    if (!file.is_open())
    {
        cout << "Error: Could not create dataset!" << endl;
        return 1;
    }

    file << "atm_id,branch_zone,cash_balance,tx_amount,status\n";

    mt19937 gen(42);

    uniform_int_distribution<int> balance(1000, 100000);
    uniform_int_distribution<int> transaction(500, 20000);
    uniform_int_distribution<int> zone(0, 3);

    string zones[] = {
        "North", "South", "East", "West"
    };

    for (int i = 1; i <= 100000; i++)
    {
        int cash = balance(gen);
        int tx = transaction(gen);

        string status;

        if (cash < 5000)
            status = "Refill_Required";
        else if (cash < 15000)
            status = "Low_Cash";
        else
            status = "Active";

        file << i << ","
             << zones[zone(gen)] << ","
             << cash << ","
             << tx << ","
             << status << "\n";
    }

    file.close();

    cout << "Dataset generated successfully!" << endl;
    cout << "Total records: 100000" << endl;

    return 0;
}
