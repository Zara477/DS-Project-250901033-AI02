# ATM Cash Dispatch Tracker

A C++ Data Structures project for ATM monitoring, cash dispatch management, and performance benchmarking using 100,000 ATM records.

## Student Information

| Detail | Information |
|---|---|
| Student Name | Zara Babar |
| Registration Number | 250901033 |
| Section | AI-02 |
| Course | IST 209111 – Data Structures |
| Semester | Fall 2026 |

**GitHub Repository:**  
https://github.com/Zara477/DS-Project-250901033-AI02

---

## 1. Project Overview

The ATM Cash Dispatch Tracker is a C++ application designed to monitor ATM cash balances, manage ATM records, identify ATMs requiring refills, and prioritize cash dispatch operations.

The project demonstrates the practical implementation of multiple data structures and compares their performance using different dataset sizes.

## 2. Problem Statement

Managing cash levels across a large number of ATMs requires an organized system to monitor balances, search ATM records, identify low-cash machines, and prioritize refills.

This project addresses these requirements by implementing different data structures to manage ATM records efficiently and support cash dispatch operations.

## 3. Key Features

- **ATM Monitoring:** Displays ATM records and their cash statuses.
- **Doubly Linked List:** Stores and manages ATM records.
- **Hash Table:** Supports ATM searches using ATM IDs.
- **AVL Tree:** Provides balanced searching using ATM IDs.
- **Max Heap:** Prioritizes ATMs for cash refills.
- **Cash Refill and Dispatch:** Updates ATM balances and statuses.
- **Data Persistence:** Saves updated records to a CSV file.
- **Performance Benchmarking:** Compares construction time, search time, and approximate memory usage.

## 4. Data Structures Implemented

| Data Structure | Main Purpose | Search Complexity |
|---|---|---|
| Doubly Linked List | Store and traverse ATM records | O(n) |
| Hash Table | Search records using ATM IDs | Average O(1), worst O(n) |
| AVL Tree | Balanced ATM record searching | O(log n) |
| Max Heap | Prioritize ATM refills | O(n) for arbitrary search |

## 5. Technologies Used

- C++
- GCC Compiler
- CSV File Handling
- Standard C++ Libraries
- Data Structures and Algorithms
- PowerShell Build Script

## 6. Project Structure

```text
ATM_Cash_Dispatch_Tracker/
│
├── src/
│   ├── ATMRecord.h
│   ├── DoublyLinkedList.h
│   ├── HashTable.h
│   ├── AVLTree.h
│   ├── MaxHeap.h
│   ├── CashDispatch.h
│   ├── DataLoader.h
│   ├── Benchmark.h
│   ├── BenchmarkSuite.cpp
│   └── main.cpp
│
├── data/
│   └── atm_data.csv
│
├── data_scripts/
│   └── generate_dataset.cpp
│
├── benchmarks/
│   ├── benchmark_results.csv
│   └── benchmark_results.txt
│
├── screenshots/
│   └── Project screenshots and benchmark graphs
│
├── scripts/
│   └── build.ps1
│
├── report/
│   ├── Project_Report.md
│   └── ATM_Cash_Dispatch_Tracker_Technical_Report.pdf
│
├── .gitignore
└── README.md
```

## 7. Dataset

The project uses a generated dataset containing **100,000 ATM records**, stored in:

`data/atm_data.csv`

The benchmark suite evaluates four dataset sizes:

- 10,000 records
- 25,000 records
- 50,000 records
- 100,000 records

## 8. How to Build and Run

Open PowerShell in the project directory.

**Compile the main application:**

```powershell
g++ src/main.cpp -o ATM_System.exe
```

**Run the application:**

```powershell
.\ATM_System.exe
```

**Compile the benchmark suite:**

```powershell
g++ src/BenchmarkSuite.cpp -o BenchmarkSuite.exe
```

**Run the benchmark suite:**

```powershell
.\BenchmarkSuite.exe
```

Benchmark results are saved in the `benchmarks/` directory.

## 9. Performance Benchmarking

The benchmark suite compares the Doubly Linked List, Hash Table, and AVL Tree across four dataset sizes.

For each data structure and dataset size, the program performs 10,000 successful search operations. Across all 12 test cases, **120,000 successful searches** are completed.

The benchmark measures:

- Construction time
- Search execution time
- Approximate working-set memory increase

### Results for 100,000 Records

| Data Structure | Construction Time (ms) | Search Time (ms) | Approx. Memory Increase (KB) |
|---|---:|---:|---:|
| Doubly Linked List | 12.1091 | 11,574.6 | 11,092 |
| Hash Table | 35.4158 | 1.7148 | 12,068 |
| AVL Tree | 48.7985 | 0.8359 | 12,228 |

**Note:** Memory values represent approximate process working-set increases during construction, not peak memory usage. Search benchmarks measure repeated successful searches, not mixed insert, delete, and update operations. Actual performance may vary with hardware and test conditions.

Complete benchmark results are available in `benchmarks/benchmark_results.csv`.

## 10. Screenshots and Visual Results

The `screenshots/` folder contains application demonstrations and benchmark graphs, including:

- Main Menu
- ATM Monitoring
- Hash Table Search
- AVL Tree Search
- Refill Priority
- Linked List
- Cash Refill
- Data Persistence
- Dataset Overview
- Search Time Comparison
- Construction Time Comparison
- Memory Usage Comparison

## 11. Conclusion

The ATM Cash Dispatch Tracker demonstrates how different data structures can be applied to a practical ATM management problem.

The implementation highlights the differences between linear searching, hash-based searching, and balanced tree searching. The benchmark results provide an empirical comparison of construction time, search time, and approximate memory usage.

The project combines data structure implementation, file handling, interactive operations, and performance analysis in a C++ application.

---

**Final Project Repository:**  
https://github.com/Zara477/DS-Project-250901033-AI02
