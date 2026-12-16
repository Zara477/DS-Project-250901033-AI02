
# ATM Cash & Denomination Dispatch Tracker

## Project Overview

A C++ Data Structures and Algorithms project
for ATM cash monitoring, refill prioritization,
and ATM record management.

## Technologies

- C++
- GCC
- Git and GitHub
- CSV Dataset

## Implemented Data Structures

1. Doubly Linked List
2. Binary Max-Heap
3. Hash Table using Separate Chaining
4. AVL Tree

## Main Features

- ATM record management
- ATM searching
- Cash refill prioritization
- Sorted ATM records
- CSV dataset loading
- Performance analysis preparation

## Dataset

Synthetic dataset target: 100,000 records.

CSV fields:

- ATM ID
- Branch Zone
- Cash Balance
- Transaction Amount
- Status

## Project Structure

- src: C++ source and header files
- data: Dataset files
- data_scripts: Dataset generator
- benchmarks: Performance results
- report: Project documentation

## Project Status
Under Development.


## Performance Benchmarking

The project compares searching performance using:

- Doubly Linked List
- Hash Table
- AVL Tree

The benchmarking module measures execution time
for repeated ATM searches.

## ATM Refill Prioritization

A Binary Max-Heap is used as a priority queue.

ATMs with the lowest cash balance receive
the highest refill priority.

## Dataset Generation

A C++ program generates 100,000 synthetic ATM
records using a reproducible random seed.

