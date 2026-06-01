# Satellite Network Management System (AVL Tree)

A C++ implementation of a satellite tracking and management system using a
self-balancing AVL tree. Built for CMSC 341 (Data Structures) at UMBC.

## What it does

Stores and manages satellite records in an AVL tree organized by satellite ID.
As satellites are added or removed, the tree automatically rebalances itself
through AVL rotations to maintain O(log n) performance at all times.

Each satellite record contains:
- Satellite ID
- Orbital altitude
- Inclination
- Operational status (Active, Decaying, Deorbited)

## Features

- Insert and remove satellite records
- Search by satellite ID
- Automatic AVL rebalancing (left, right, left-right, right-left rotations)
- Remove all deorbited satellites from the network
- Count satellites by orbital inclination category
- Deep-copy support via overloaded assignment operator
- Tree traversal and network reporting

## Two Deletion Approaches

This project includes two implementations of AVL deletion to compare approaches:

**satnet.cpp** — Manual deletion:
- Finds the node directly
- Handles the three BST deletion cases explicitly
- Rebalances the tree afterward
- Directly manipulates successor nodes

**satnetCopy.cpp** — Recursive deletion:
- Deletes node recursively
- Updates height at each level
- Computes balance factor
- Performs appropriate rotation

## Project Structure

| File | Description |
|---|---|
| `satnet.h` | Class interface and declarations |
| `satnet.cpp` | Primary AVL tree implementation |
| `satnetCopy.cpp` | Alternative recursive deletion implementation |
| `driver.cpp` | Instructor-provided demonstration program |
| `mytest.cpp` | Student-written test suite |

## Test Coverage (mytest.cpp)

- AVL balance property after insertion
- AVL balance property after deletion
- BST ordering property
- Left and right rotation correctness
- Deorbited satellite removal
- Deep copy via assignment operator
- Edge cases (empty tree, single node, duplicate IDs)

## How to Build and Run

```bash
# Build the test suite
make

# Run tests
make run

# Check for memory leaks
make val
```

## Technical Concepts

- AVL Trees and self-balancing BSTs
- Tree rotations (single and double)
- Recursive algorithms
- Dynamic memory management
- Deep copy operations
- In-order tree traversal
- Performance optimization through balancing

## Course

CMSC 341 — Data Structures, University of Maryland Baltimore County (UMBC)