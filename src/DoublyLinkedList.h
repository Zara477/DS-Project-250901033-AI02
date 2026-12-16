#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include "ATMRecord.h"
#include <iostream>
using namespace std;

class DoublyLinkedList
{
private:

    struct Node
    {
        ATMRecord data;
        Node* prev;
        Node* next;

        Node(const ATMRecord& record)
        {
            data = record;
            prev = nullptr;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;
    int count;

public:

    DoublyLinkedList()
    {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Prevent accidental copying of owned nodes
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Insert a new ATM record at the end
    void insertEnd(const ATMRecord& record)
    {
        Node* newNode = new Node(record);

        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        count++;
    }

    // Search for an ATM record by ID
    bool search(int id, ATMRecord& result) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data.atm_id == id)
            {
                result = current->data;
                return true;
            }

            current = current->next;
        }

        return false;
    }

    
// Update cash balance using ATM ID
bool updateCashBalance(int id, double newBalance)
{
    Node* current = head;

    while (current != nullptr)
    {
        if (current->data.atm_id == id)
        {
            current->data.cash_balance = newBalance;

            if (newBalance < 5000)
                current->data.status = "Refill_Required";
            else if (newBalance < 15000)
                current->data.status = "Low_Cash";
            else
                current->data.status = "Active";

            return true;
        }

        current = current->next;
    }

    return false;
}

    // Delete a record by ID
    bool deleteRecord(int id)
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data.atm_id == id)
            {
                if (current->prev != nullptr)
                    current->prev->next = current->next;
                else
                    head = current->next;

                if (current->next != nullptr)
                    current->next->prev = current->prev;
                else
                    tail = current->prev;

                delete current;
                count--;

                return true;
            }

            current = current->next;
        }

        return false;
    }

    // Display all ATM records
    void display() const
    {
        Node* current = head;

        if (current == nullptr)
        {
            cout << "No ATM records available." << endl;
            return;
        }

        while (current != nullptr)
        {
            cout << "ATM ID: "
                 << current->data.atm_id << endl;

            cout << "Branch Zone: "
                 << current->data.branch_zone << endl;

            cout << "Cash Balance: "
                 << current->data.cash_balance << endl;

            cout << "Transaction Amount: "
                 << current->data.tx_amount << endl;

            cout << "Status: "
                 << current->data.status << endl;

            cout << "------------------------" << endl;

            current = current->next;
        }
    }

    // Display records in reverse order
    void displayReverse() const
    {
        Node* current = tail;

        while (current != nullptr)
        {
            cout << "ATM ID: "
                 << current->data.atm_id << endl;

            current = current->prev;
        }
    }

    int size() const
    {
        return count;
    }

    bool isEmpty() const
    {
        return head == nullptr;
    }

    // Release dynamically allocated memory
    ~DoublyLinkedList()
    {
        Node* current = head;

        while (current != nullptr)
        {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        count = 0;
    }
};

#endif