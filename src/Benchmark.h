#include <vector>
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "ATMRecord.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"
#include "AVLTree.h"

#include <iostream>
#include <chrono>
using namespace std;
using namespace chrono;

void runBenchmarks(
    const vector<ATMRecord>& records,
    const DoublyLinkedList& list,
    const HashTable& hash,
    const AVLTree& tree)
{
    if (records.empty())
    {
        cout << "No records available for benchmarking.\n";
        return;
    }

    int searchID = records.back().atm_id;
    const int repetitions = 10000;

    ATMRecord result;
    volatile int hits = 0;

    cout << "\n========== PERFORMANCE BENCHMARK ==========\n";
    cout << "Records: " << records.size() << endl;
    cout << "Search ID: " << searchID << endl;
    cout << "Repetitions: " << repetitions << endl;

    // Linked List Search
    auto start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (list.search(searchID, result))
            hits++;
    }

    auto end = high_resolution_clock::now();

    auto listTime =
        duration_cast<microseconds>(end - start).count();

    // Hash Table Search
    start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (hash.search(searchID, result))
            hits++;
    }

    end = high_resolution_clock::now();

    auto hashTime =
        duration_cast<microseconds>(end - start).count();

    // AVL Tree Search
    start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (tree.search(searchID, result))
            hits++;
    }

    end = high_resolution_clock::now();

    auto treeTime =
        duration_cast<microseconds>(end - start).count();

    cout << "\nRESULTS:\n";

    cout << "Doubly Linked List: "
         << listTime << " microseconds\n";

    cout << "Hash Table: "
         << hashTime << " microseconds\n";

    cout << "AVL Tree: "
         << treeTime << " microseconds\n";

    cout << "\nSuccessful searches: " << hits << endl;

cout << "Benchmark completed!\n";
}

#endif
