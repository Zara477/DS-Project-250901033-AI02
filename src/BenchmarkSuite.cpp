#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include <algorithm>
#include "ATMRecord.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"
#include "AVLTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>

using namespace chrono;

using std::string;
using std::vector;
using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::stringstream;
using std::getline;
using std::stoi;
using std::stod;
using std::max;

struct BenchmarkResult
{
    int datasetSize;
    string structure;
    double constructionTimeMs;
    double searchTimeMs;
    int successfulSearches;
    long long checksum;
    long long memoryIncreaseKB;
};

// Read current process working-set memory
long long getMemoryKB()
{
    PROCESS_MEMORY_COUNTERS pmc;

    if (GetProcessMemoryInfo(
        GetCurrentProcess(),
        &pmc,
        sizeof(pmc)))
    {
        return pmc.WorkingSetSize / 1024;
    }

    return -1;
}

// Load ATM records from CSV
bool loadRecords(
    const string& filename,
    vector<ATMRecord>& records)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    string line;
    getline(file, line); // Skip header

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

            getline(ss, atm.status);

            records.push_back(atm);
        }
        catch (...)
        {
            cout << "Warning: Invalid CSV row skipped.\n";
        }
    }

    return !records.empty();
}

// Measure repeated searches
template <typename DataStructure>
void measureSearch(
    const DataStructure& structure,
    int searchID,
    int repetitions,
    double& searchTimeMs,
    int& successfulSearches,
    long long& checksum)
{
    ATMRecord result;

    successfulSearches = 0;
    checksum = 0;

    auto start = steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        if (structure.search(searchID, result))
        {
            successfulSearches++;
            checksum += result.atm_id;
        }
    }

    auto end = steady_clock::now();

    searchTimeMs =
        duration<double, milli>(end - start).count();
}

int main()
{
    vector<ATMRecord> allRecords;

    if (!loadRecords("data/atm_data.csv", allRecords))
    {
        cout << "Dataset loading failed.\n";
        return 1;
    }

    const int datasetSizes[] = {
        10000, 25000, 50000, 100000
    };

    const int repetitions = 10000;

    vector<BenchmarkResult> results;

    cout << "\n===== ATM BENCHMARK SUITE =====\n";
    cout << "Available records: " << allRecords.size() << endl;
    cout << "Search repetitions: " << repetitions << endl;

    for (int requestedSize : datasetSizes)
    {
        if (requestedSize > static_cast<int>(allRecords.size()))
        {
            cout << "\nSkipping " << requestedSize
                 << " records: dataset is too small.\n";
            continue;
        }

        vector<ATMRecord> records(
            allRecords.begin(),
            allRecords.begin() + requestedSize
        );

        int searchID = records.back().atm_id;

        cout << "\nTesting " << requestedSize
             << " records...\n";

        // 1. Doubly Linked List
        {
            DoublyLinkedList list;

            long long memoryBefore = getMemoryKB();

            auto start = steady_clock::now();

            for (const ATMRecord& atm : records)
                list.insertEnd(atm);

            auto end = steady_clock::now();

            double constructionTime =
                duration<double, milli>(end - start).count();

            long long memoryAfter = getMemoryKB();

            double searchTime;
            int hits;
            long long checksum;

            measureSearch(
                list, searchID, repetitions,
                searchTime, hits, checksum
            );

            results.push_back({
                requestedSize,
                "Doubly Linked List",
                constructionTime,
                searchTime,
                hits,
                checksum,
                (memoryBefore >= 0 && memoryAfter >= 0)
                    ? max(0LL, memoryAfter - memoryBefore)
                    : -1
            });
        }

        // 2. Hash Table
        {
            HashTable hash;

            long long memoryBefore = getMemoryKB();

            auto start = steady_clock::now();

            for (const ATMRecord& atm : records)
                hash.insert(atm);

            auto end = steady_clock::now();

            double constructionTime =
                duration<double, milli>(end - start).count();

            long long memoryAfter = getMemoryKB();

            double searchTime;
            int hits;
            long long checksum;

            measureSearch(
                hash, searchID, repetitions,
                searchTime, hits, checksum
            );

            results.push_back({
                requestedSize,
                "Hash Table",
                constructionTime,
                searchTime,
                hits,
                checksum,
                (memoryBefore >= 0 && memoryAfter >= 0)
                    ? max(0LL, memoryAfter - memoryBefore)
                    : -1
            });
        }

        // 3. AVL Tree
        {
            AVLTree tree;

            long long memoryBefore = getMemoryKB();

            auto start = steady_clock::now();

            for (const ATMRecord& atm : records)
                tree.insert(atm);

            auto end = steady_clock::now();

            double constructionTime =
                duration<double, milli>(end - start).count();

            long long memoryAfter = getMemoryKB();

            double searchTime;
            int hits;
            long long checksum;

            measureSearch(
                tree, searchID, repetitions,
                searchTime, hits, checksum
            );

            results.push_back({
                requestedSize,
                "AVL Tree",
                constructionTime,
                searchTime,
                hits,
                checksum,
                (memoryBefore >= 0 && memoryAfter >= 0)
                    ? max(0LL, memoryAfter - memoryBefore)
                    : -1
            });
        }
    }

    // Export results to CSV
    ofstream output("benchmarks/benchmark_results.csv");

    if (!output.is_open())
    {
        cout << "Error: Cannot create benchmark CSV.\n";
        return 1;
    }

    output << "DatasetSize,DataStructure,"
           << "ConstructionTimeMs,SearchTimeMs,"
           << "SuccessfulSearches,Checksum,"
           << "WorkingSetIncreaseKB_Approx\n";

    for (const BenchmarkResult& result : results)
    {
        output << result.datasetSize << ","
               << result.structure << ","
               << result.constructionTimeMs << ","
               << result.searchTimeMs << ","
               << result.successfulSearches << ","
               << result.checksum << ","
               << result.memoryIncreaseKB << "\n";
    }

    output.close();

    cout << "\n===== BENCHMARK RESULTS =====\n";

    for (const BenchmarkResult& result : results)
    {
        cout << "\nDataset: " << result.datasetSize
             << " | " << result.structure << endl;

        cout << "Construction time: "
             << result.constructionTimeMs << " ms\n";

        cout << "Search time: "
             << result.searchTimeMs << " ms\n";

        cout << "Successful searches: "
             << result.successfulSearches << endl;

        cout << "Checksum: "
             << result.checksum << endl;

        cout << "Approx. working-set increase: "
             << result.memoryIncreaseKB << " KB\n";
    }

    cout << "\nBenchmark completed!\n";
    cout << "Results saved to benchmarks/benchmark_results.csv\n";

    return 0;
}
