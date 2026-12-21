# ATM Cash Dispatch Tracker
## Data Structures Project Report

**Student Name:** Zara Babar  
**Registration Number:** 250901033  
**Section:** AI-02  
**Course:** Data Structures  
**GitHub Repository:** https://github.com/Zara477/DS-Project-250901033-AI02

---

# 1. Title Page, GitHub Link & Problem Formulation

## 1.1 Problem Background

ATMs require regular cash monitoring and refilling to ensure that cash remains available to customers. Managing a large number of ATMs manually can be time-consuming and inefficient.

## 1.2 Problem Statement

The ATM Cash Dispatch Tracker is a C++ application designed to manage ATM records, monitor cash balances, identify ATMs requiring refills, and prioritize cash dispatch operations using suitable data structures.

## 1.3 Project Objectives

- Monitor ATM cash balances and statuses.
- Search ATM records using ATM IDs.
- Identify ATMs requiring cash refills.
- Prioritize ATMs for refill operations.
- Update and permanently save ATM balances.
- Compare the performance of different data structures.

## 1.4 Dataset Schema and Scale

The system uses a generated dataset containing 100,000 ATM records stored in `data/atm_data.csv`. Each record contains ATM information, including its ID, location, cash balance, and status.

---

# 2. Theoretical Complexity Analysis

The project implements four data structures: Doubly Linked List, Hash Table, AVL Tree, and Max Heap.

## 2.1 Doubly Linked List

- Search: Best O(1), Average O(n), Worst O(n).
- Insertion at the beginning: O(1).
- Deletion of a known node: O(1).
- Space Complexity: O(n).

The Doubly Linked List stores ATM records in nodes connected through previous and next pointers. Searching may require sequential traversal.

## 2.2 Hash Table

- Search: Best O(1), Average O(1), Worst O(n).
- Insertion: Average O(1), Worst O(n).
- Deletion: Average O(1), Worst O(n).
- Collision Handling: Separate Chaining.
- Space Complexity: O(n).

The Hash Table uses a hash function to locate ATM records. Separate chaining handles collisions by maintaining linked chains.

## 2.3 AVL Tree

- Search: O(log n).
- Insertion: O(log n).
- Deletion: O(log n).
- Worst-case height: O(log n).
- Space Complexity: O(n).

The AVL Tree maintains balance through rotations after insertion and deletion operations.

## 2.4 Max Heap

- Access Maximum Element: O(1).
- Insertion: O(log n).
- Extract Maximum: O(log n).
- Building the Heap: O(n).
- Searching for an arbitrary element: O(n).
- Space Complexity: O(n).

The Max Heap is used to prioritize ATM refill operations.

## 2.5 Complexity Comparison

| Data Structure | Average Search | Worst Search | Space |
|---|---|---|---|
| Doubly Linked List | O(n) | O(n) | O(n) |
| Hash Table | O(1) | O(n) | O(n) |
| AVL Tree | O(log n) | O(log n) | O(n) |
| Max Heap | O(n) | O(n) | O(n) |

---

# 3. System Architecture & Implementation Details

## 3.1 System Architecture

The application is developed in C++ and uses four data structures to manage ATM records and cash dispatch operations.

- **Doubly Linked List:** Stores ATM records using connected nodes.
- **Hash Table:** Supports efficient ATM ID searching through separate chaining.
- **AVL Tree:** Maintains balanced ATM records using rotations.
- **Max Heap:** Prioritizes ATM refill operations.

## 3.2 Main System Features

The application provides the following features:

- ATM monitoring and status counting.
- ATM searching through Hash Table and AVL Tree.
- Refill priority queue.
- Doubly Linked List record display.
- Cash refill and dispatch operations.
- Performance statistics.
- CSV data loading and saving.
- Dataset generation and benchmarking.

## 3.3 Implementation and Data Persistence

ATM records are loaded from a CSV dataset containing 100,000 records. The system provides a menu-based interface for monitoring, searching, displaying records, and managing cash refills.

The application validates cash refill operations before updating ATM balances. After a successful refill, updated records are saved to the CSV file. This ensures that changes remain available when the application is restarted.

## 3.4 Error Handling

The system includes validation for ATM searches and cash refill operations. It checks ATM records and cash values before processing updates to reduce invalid operations.

## 3.5 Project Organization

The project is organized into separate folders for source code, datasets, benchmark results, scripts, and screenshots. Individual header files contain the implementations of the data structures and system operations.

---

# 4. Experimental Setup & Empirical Benchmarks

## 4.1 Experimental Setup

The project was tested using four dataset sizes:

- 10,000 ATM records.
- 25,000 ATM records.
- 50,000 ATM records.
- 100,000 ATM records.

Each data structure was tested using 10,000 search operations for every dataset size. Construction time, search time, and approximate working-set increase were recorded.

**Testing Environment:**

| Component | Specification |
|---|---|
| Processor | 11th Gen Intel Core i7-1185G7 @ 3.00 GHz |
| Operating System | Windows 11 Pro 64-bit |
| Available RAM | 7.73 GB |
| Programming Language | C++ |
| Compiler | GCC 16.2.0 |

## 4.2 Search Time Results

| Dataset Size | Doubly Linked List (ms) | Hash Table (ms) | AVL Tree (ms) |
|---:|---:|---:|---:|
| 10,000 | 262.378 | 0.5731 | 0.6827 |
| 25,000 | 1,856.12 | 1.1803 | 2.8545 |
| 50,000 | 4,586.8 | 1.0923 | 0.8034 |
| 100,000 | 11,574.6 | 1.7148 | 0.8359 |

**Figure 1: Search Time Comparison of Data Structures**

![Search Time Comparison](../screenshots/11_Search_Time.png)

## 4.3 Construction Time Results

| Dataset Size | Doubly Linked List (ms) | Hash Table (ms) | AVL Tree (ms) |
|---:|---:|---:|---:|
| 10,000 | 1.2699 | 2.7917 | 4.3091 |
| 25,000 | 3.2426 | 8.6232 | 19.0204 |
| 50,000 | 10.6331 | 15.1152 | 25.9831 |
| 100,000 | 12.1091 | 35.4158 | 48.7985 |

**Figure 2: Construction Time Comparison of Data Structures**

![Construction Time Comparison](../screenshots/12_Construction_Time.png)

## 4.4 Memory Usage Results

The following values represent approximate working-set increases during construction.

| Dataset Size | Doubly Linked List (KB) | Hash Table (KB) | AVL Tree (KB) |
|---:|---:|---:|---:|
| 10,000 | 1,180 | 2,208 | 992 |
| 25,000 | 1,796 | 2,796 | 2,888 |
| 50,000 | 5,380 | 5,748 | 5,984 |
| 100,000 | 11,092 | 12,068 | 12,228 |

**Figure 3: Memory Usage Comparison of Data Structures**

![Memory Usage Comparison](../screenshots/13_Memory_Usage.png)

The memory measurements are approximate working-set increases, not independently measured peak RAM values.

## 4.5 Benchmark Verification

A total of 12 benchmark tests were performed across the four dataset sizes and three data structures. Each test performed 10,000 search operations.

- Total successful searches: 120,000.
- Benchmark dataset sizes: 10,000 to 100,000 records.
- Benchmark results were exported to CSV format for further analysis.

---

# 5. Comparative Verdict & Trade-off Analysis

The experimental results demonstrate differences in the performance of the implemented data structures.

**Doubly Linked List:** It has simple insertion and deletion operations when the relevant node is known. However, searching becomes slower as the dataset increases because records may need to be traversed sequentially.

**Hash Table:** It provides very fast average-case searching. However, its construction time and memory requirements can be higher because of its table structure and collision-handling chains.

**AVL Tree:** It maintains balanced searching and provides O(log n) search complexity. Its construction takes additional time because of the balancing operations.

**Max Heap:** It is suitable for prioritizing ATM refill operations because the highest-priority element can be accessed efficiently. It is not intended for efficient arbitrary ATM ID searching.

## 5.1 Overall Comparison

The Hash Table and AVL Tree performed significantly better than the Doubly Linked List in search operations. The Doubly Linked List had the lowest construction time in the recorded tests, while the AVL Tree required more construction time because of balancing operations.

The results show that the most suitable data structure depends on the operation being performed. Hash Tables are useful for fast average-case searching, AVL Trees provide balanced searching, Doubly Linked Lists support flexible record management, and Max Heaps support refill prioritization.

No definite crossover point was established from these four dataset sizes.

---

# 6. Conclusion & AI/Reference Declaration

## 6.1 Conclusion

The ATM Cash Dispatch Tracker demonstrates the practical application of data structures in an ATM management system. It combines ATM monitoring, searching, refill prioritization, cash updates, file handling, and performance benchmarking.

The project successfully implements a Doubly Linked List, Hash Table, AVL Tree, and Max Heap. Testing with up to 100,000 ATM records demonstrates how different data structures affect construction time, searching performance, and approximate memory usage.

The project also demonstrates data persistence by saving updated ATM balances to a CSV file.

## 6.2 AI and Reference Declaration

AI assistance was used for learning support, debugging guidance, and help with organizing project documentation. The project implementation, testing, and benchmark execution were carried out as part of the student's project work.

The dataset was generated using the project's dataset-generation program. No external dataset source is claimed.

---

## Project Screenshots

### Figure 4: Main Menu
![Main Menu](../screenshots/01_Main_Menu.png)

### Figure 5: ATM Monitoring
![ATM Monitoring](../screenshots/02_ATM_Monitoring.png)

### Figure 6: Hash Table Search
![Hash Table Search](../screenshots/03_Hash_Search.png)

### Figure 7: AVL Tree Search
![AVL Tree Search](../screenshots/04_AVL_Search.png)

### Figure 8: Refill Priority Queue
![Refill Priority Queue](../screenshots/05_Refill_Priority.png)

### Figure 9: Doubly Linked List Display
![Doubly Linked List](../screenshots/06_Linked_List.png)

### Figure 10: Performance Benchmark
![Performance Benchmark](../screenshots/07_Benchmark.png)

### Figure 11: Cash Refill
![Cash Refill](../screenshots/08_Cash_Refill.png)

### Figure 12: Persistent Balance After Restart
![Persistent Balance](../screenshots/09_Persistent_Balance.png)

### Figure 13: Dataset CSV File
![Dataset](../screenshots/10_Dataset.png)
