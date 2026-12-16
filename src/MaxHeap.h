
#ifndef MAX_HEAP_H
#define MAX_HEAP_H

#include "ATMRecord.h"
#include <iostream>
#include <vector>
using namespace std;

class MaxHeap
{
private:

    vector<ATMRecord> heap;

    // Lower cash balance means higher refill priority
    bool hasHigherPriority(const ATMRecord& a,
                           const ATMRecord& b) const
    {
        if (a.cash_balance != b.cash_balance)
            return a.cash_balance < b.cash_balance;

        return a.atm_id < b.atm_id;
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;

            if (hasHigherPriority(heap[index], heap[parent]))
            {
                swap(heap[index], heap[parent]);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        int n = static_cast<int>(heap.size());

        while (true)
        {
            int highest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < n &&
                hasHigherPriority(heap[left], heap[highest]))
            {
                highest = left;
            }

            if (right < n &&
                hasHigherPriority(heap[right], heap[highest]))
            {
                highest = right;
            }

            if (highest == index)
                break;

            swap(heap[index], heap[highest]);
            index = highest;
        }
    }

public:

    // Insert ATM into refill priority queue
    void insert(const ATMRecord& atm)
    {
        heap.push_back(atm);
        heapifyUp(static_cast<int>(heap.size()) - 1);
    }

    // View the highest-priority ATM
    bool peek(ATMRecord& result) const
    {
        if (heap.empty())
            return false;

        result = heap[0];
        return true;
    }

    // Remove and return the highest-priority ATM
    bool extractMax(ATMRecord& result)
    {
        if (heap.empty())
            return false;

        result = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
            heapifyDown(0);

        return true;
    }

    
void clear()
{
    heap.clear();
}

    // Display refill priority order
    void display() const
    {
        if (heap.empty())
        {
            cout << "No ATMs in refill queue." << endl;
            return;
        }

        cout << "\nATM REFILL PRIORITY QUEUE\n";

        for (int i = 0; i < static_cast<int>(heap.size()); i++)
        {
            cout << "ATM ID: " << heap[i].atm_id
                 << " | Cash: " << heap[i].cash_balance
                 << " | Zone: " << heap[i].branch_zone
                 << " | Status: " << heap[i].status
                 << endl;
        }
    }

    int size() const
    {
        return static_cast<int>(heap.size());
    }

    bool isEmpty() const
    {
        return heap.empty();
    }
};

#endif
