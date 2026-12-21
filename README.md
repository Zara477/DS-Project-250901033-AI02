# ATM Cash Dispatch Tracker

## Project Overview
The ATM Cash Dispatch Tracker is a C++ application designed to monitor ATM cash balances, manage ATM records, prioritize cash refills, and track cash dispatch operations.

## Problem Statement
ATM operators need an efficient way to monitor cash levels across multiple ATMs, identify machines requiring refills, and prioritize cash dispatches. This project uses different data structures to manage ATM records and support these operations.

## Features
1. **ATM Monitoring:** Displays total ATMs and counts of Active, Low Cash, and Refill Required ATMs.
2. **Doubly Linked List:** Stores and manages ATM records.
3. **Hash Table:** Supports ATM record searching using ATM IDs.
4. **AVL Tree:** Provides balanced searching using ATM IDs.
5. **Max Heap:** Prioritizes ATMs for cash refills based on cash balance.
6. **Cash Refill and Dispatch:** Updates ATM balances and statuses.
7. **Data Persistence:** Saves updated ATM records to a CSV file.
8. **Performance Benchmarking:** Compares searching performance across data structures.

## Technologies Used
- C++
- GCC Compiler
- CSV File Handling
- Data Structures and Algorithms

## Project Structure
- `src/` - Source code and data structures.
- `data/` - ATM dataset.
- `data_scripts/` - Dataset generation program.
- `benchmarks/` - Benchmark results.
- `report/` - Project documentation.
- `screenshots/` - Project screenshots.
- `scripts/` - Build script.

## How to Compile and Run

Compile:
```bash
g++ src/main.cpp -o ATM_System.exe
```

Run:
```powershell
.\ATM_System.exe
```

## Dataset
The project uses a generated dataset containing 100,000 ATM records stored in `data/atm_data.csv`.

## Data Persistence
ATM balance updates are saved to the CSV file and remain available after restarting the program.

## Performance Benchmark Results

The project compares three data structures using 100,000 ATM records and 10,000 search repetitions per structure.

| Data Structure | Execution Time |
|---|---:|
| Doubly Linked List | 13,161,816 microseconds |
| Hash Table | 1,645 microseconds |
| AVL Tree | 788 microseconds |

All 30,000 searches completed successfully.

*These are the results of the recorded benchmark run; performance may vary across systems and test conditions.*