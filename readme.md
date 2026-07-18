# Sparse Matrix

## Introduction
Originally developed as a Data Structures assignment at the Federal University of Ceará (UFC), this project has been refactored into a lightweight, single-header C++ library (`sparse_matrix.h`).

## What is a Sparse Matrix?
A sparse matrix is a memory-efficient data structure optimized for matrices populated primarily with zeros. Instead of allocating contiguous memory for all $N \times M$ elements, it utilizes a 2D linked-list architecture with sentinel nodes to store only non-zero values. This prevents the allocation of unused memory blocks, scaling logarithmically with data density rather than dimensions.

## Memory Scaling Evidence
The chart below illustrates the memory consumption (in MB) between a standard C++ dense matrix and this sparse matrix implementation. 

**Conditions:** 
* Data type: `int` 
* Sparse fill rate: 10%
* Dense cell: 4 bytes | Sparse Node: 32 bytes

![Memory Comparison Graph](./comparison.png)

## Usage
Include the header to instantiate and use the matrix:

```cpp
#include "sparse_matrix.h"

int main() {
    SparseMatrix<int> mat(3, 3);
    
    // Insert value
    mat.insert(1, 1, 10);
    
    // Retrieve value
    int val = mat.get(1, 1);
    
    return 0;
}
```
