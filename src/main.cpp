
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
        refillHeap.insert(atm);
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
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Exiting menu.\n";
            break;
        }

        if (choice == 1)
        {
            cout << "\nTotal ATM records: "
                 << atmList.size() << endl;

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

            if (refillHeap.peek(highestPriority))
            {
                cout << "\nHIGHEST REFILL PRIORITY\n";
                cout << "ATM ID: "
                     << highestPriority.atm_id << endl;
                cout << "Cash Balance: "
                     << highestPriority.cash_balance << endl;
                cout << "Zone: "
                     << highestPriority.branch_zone << endl;
                cout << "Status: "
                     << highestPriority.status << endl;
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
            cout << "\n====== PERFORMANCE STATISTICS ======\n";

            cout << "Linked List records: "
                 << atmList.size() << endl;

            cout << "Heap records: "
                 << refillHeap.size() << endl;

            cout << "Hash Table records: "
                 << atmHash.size() << endl;

            cout << "AVL Tree loaded successfully.\n";
        }
        else if (choice == 7)
        {
            cout << "\nThank you for using ATM Tracker!\n";
        }
        else
        {
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}

