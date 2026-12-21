#include "Benchmark.h"
#include "CashDispatch.h"
#include <iostream>
#include <vector>

#include "ATMRecord.h"
#include "DataLoader.h"
#include "DoublyLinkedList.h"
#include "MaxHeap.h"
#include "HashTable.h"
#include "AVLTree.h"

using namespace std;

int main()
{
    vector<ATMRecord> records;

    DoublyLinkedList atmList;
    MaxHeap refillHeap;
    HashTable atmHash;
    AVLTree atmTree;
    CashDispatch dispatcher;

    cout << "====================================\n";
    cout << "     ATM CASH DISPATCH TRACKER\n";
    cout << "====================================\n";

    cout << "\nLoading ATM dataset...\n";

    if (!loadATMData("data/atm_data.csv", records))
    {
        cout << "\nDataset unavailable.\n";
        cout << "Please generate the dataset first.\n";
        return 1;
    }

    // Insert records into all four data structures
    for (const ATMRecord& atm : records)
{
    atmList.insertEnd(atm);

    // Only ATMs requiring attention enter the refill queue
    if (atm.status == "Refill_Required" ||
        atm.status == "Low_Cash")
    {
        refillHeap.insert(atm);
    }

    atmHash.insert(atm);
    atmTree.insert(atm);
}

    cout << "\nAll data structures initialized!\n";
    cout << "Total records: " << records.size() << endl;

    int choice;

    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. ATM Monitoring\n";
        cout << "2. Search ATM (Hash Table)\n";
        cout << "3. Search ATM (AVL Tree)\n";
        cout << "4. Refill Priority Queue (Max Heap)\n";
        cout << "5. Display ATM Records (Linked List)\n";
        cout << "6. Performance Statistics\n";
        cout << "7. Cash Refill and Dispatch\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Exiting menu.\n";
            break;
        }

        if (choice == 1)
{
    int active = 0;
    int lowCash = 0;
    int refillRequired = 0;

    for (const ATMRecord& atm : records)
    {
        if (atm.status == "Active")
            active++;
        else if (atm.status == "Low_Cash")
            lowCash++;
        else if (atm.status == "Refill_Required")
            refillRequired++;
    }

    cout << "\n========== ATM MONITORING ==========\n";
    cout << "Total ATMs: " << records.size() << endl;
    cout << "Active ATMs: " << active << endl;
    cout << "Low Cash ATMs: " << lowCash << endl;
    cout << "Refill Required: " << refillRequired << endl;
}
        else if (choice == 2)
        {
            int id;
            ATMRecord result;

            cout << "Enter ATM ID: ";
            cin >> id;

            if (atmHash.search(id, result))
            {
                cout << "\nATM FOUND!\n";
                cout << "ID: " << result.atm_id << endl;
                cout << "Zone: " << result.branch_zone << endl;
                cout << "Cash: " << result.cash_balance << endl;
                cout << "Status: " << result.status << endl;
            }
            else
            {
                cout << "ATM not found.\n";
            }
        }
        else if (choice == 3)
        {
            int id;
            ATMRecord result;

            cout << "Enter ATM ID: ";
            cin >> id;

            if (atmTree.search(id, result))
            {
                cout << "\nATM FOUND IN AVL TREE!\n";
                cout << "ID: " << result.atm_id << endl;
                cout << "Zone: " << result.branch_zone << endl;
                cout << "Cash: " << result.cash_balance << endl;
                cout << "Status: " << result.status << endl;
            }
            else
            {
                cout << "ATM not found.\n";
            }
        }
        else if (choice == 4)
        {

    ATMRecord highestPriority;

    cout << "\n========== REFILL PRIORITY QUEUE ==========\n";

    if (refillHeap.peek(highestPriority))
    {
        cout << "Highest Priority ATM:\n";
        cout << "ATM ID: " << highestPriority.atm_id << endl;
        cout << "Cash Balance: " << highestPriority.cash_balance << endl;
        cout << "Zone: " << highestPriority.branch_zone << endl;
        cout << "Status: " << highestPriority.status << endl;

        cout << "\nTotal ATMs in Queue: "
             << refillHeap.size() << endl;
    }
    else
    {
        cout << "Refill queue is empty.\n";
    }
        }
        else if (choice == 5)
        {
            cout << "\nATM RECORDS\n";
            atmList.display();
        }
        else if (choice == 6)
{
    runBenchmarks(records, atmList, atmHash, atmTree);
}
        else if (choice == 7)
{
    int id;
    double amount;
    bool found = false;

    cout << "Enter ATM ID: ";
    cin >> id;

    cout << "Enter dispatch amount: ";
    cin >> amount;

    for (ATMRecord& atm : records)
    {
        if (atm.atm_id == id)
        {
            if (dispatcher.refillATM(atm, amount))
            {
                atmList.updateCashBalance(id, atm.cash_balance);
                atmHash.updateCashBalance(id, atm.cash_balance);
                atmTree.updateCashBalance(id, atm.cash_balance);

                refillHeap.clear();

                for (const ATMRecord& record : records)
                {
                    if (record.status == "Refill_Required" ||
                        record.status == "Low_Cash")
                    {
                        refillHeap.insert(record);
                    }
                }
                if (saveATMData("data/atm_data.csv", records))
{
    cout << "Dataset updated successfully!" << endl;
}
            }

            found = true;
            break;
        }
    }

    if (!found)
        cout << "ATM not found!\n";
}
else if (choice == 8)
{
    cout << "Thank you for using ATM Tracker!\n";
}

    } while (choice != 8);

    return 0;
}

