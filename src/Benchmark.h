
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "ATMRecord.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"
#include "AVLTree.h"

#include <iostream>
#include <vector>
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
    long long hits = 0;
    long long checksum = 0;

    cout << "\n========== PERFORMANCE BENCHMARK ==========\n";
    cout << "Records: " << records.size() << endl;
    cout << "Search ID: " << searchID << endl;
    cout << "Repetitions per structure: " << repetitions << endl;

    // Doubly Linked List Benchmark
    auto start = steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (list.search(searchID, result))
        {
            hits++;
            checksum += result.atm_id;
        }
    }

    auto end = steady_clock::now();

    auto listTime =
        duration_cast<microseconds>(end - start).count();

    // Hash Table Benchmark
    start = steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (hash.search(searchID, result))
        {
            hits++;
            checksum += result.atm_id;
        }
    }

    end = steady_clock::now();

    auto hashTime =
        duration_cast<microseconds>(end - start).count();

    // AVL Tree Benchmark
    start = steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (tree.search(searchID, result))
        {
            hits++;
            checksum += result.atm_id;
        }
    }

    end = steady_clock::now();

    auto treeTime =
        duration_cast<microseconds>(end - start).count();

    cout << "\n========== RESULTS ==========\n";

    cout << "Doubly Linked List: "
         << listTime << " microseconds\n";

    cout << "Hash Table: "
         << hashTime << " microseconds\n";

    cout << "AVL Tree: "
         << treeTime << " microseconds\n";

    cout << "\nSuccessful searches: " << hits << endl;
    cout << "Verification checksum: " << checksum << endl;

    cout << "\nBenchmark completed!\n";
}

#endif

