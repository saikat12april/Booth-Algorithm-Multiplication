# Booth’s Multiplication Algorithm — Sequential and Parallel Implementations (OpenMP)

This repository provides a complete implementation and performance evaluation of **Booth’s Algorithm** for binary multiplication.  
It includes both a **sequential version** and a **parallel version** using **OpenMP**, operating on datasets of signed 5-bit binary numbers.

---

## 1. Overview

Booth’s Algorithm is an efficient technique for multiplying signed binary integers in two’s complement representation.  
This project demonstrates:

- Sequential and parallel implementations of Booth’s Algorithm.
- Evaluation of performance metrics such as total execution time, time per operation, and throughput (operations per second).
- Comparison of results between sequential and parallel executions.

All input data, results, and comparison metrics are structured for automated testing and reproducibility.

---

## 2. Project Structure

Booths-Multiplication/
│
├── dataset/
│ └── input_data.txt
│
├── results/
│ ├── sequential_results.txt
│ ├── parallel_results_2_threads.txt
│ ├── parallel_results_4_threads.txt
│ ├── parallel_results_8_threads.txt
│ ├── comparison.txt
│
├── src/
│ ├── booth_sequential.c
│ └── booth_parallel.c
│
├── Makefile
├── .gitignore
└── README.md




- **dataset/** – Contains input binary pairs (multiplicand and multiplier) of 5 bits each.  
- **results/** – Contains generated results and performance metrics.  
- **src/** – Source code for sequential and parallel implementations.  
- **Makefile** – Build automation for compilation and execution.  
- **.gitignore** – Standard ignore list for compiled objects, logs, and temporary files.  

---

## 3. Implementation Details

### 3.1 Sequential Version
The sequential version performs Booth’s multiplication for each dataset entry in a single thread, producing binary results in 10-bit two’s complement format.

### 3.2 Parallel Version (OpenMP)
The parallel version distributes the workload across multiple threads using OpenMP’s `#pragma omp parallel for` directive.  
Performance metrics are recorded per thread count (e.g., 2, 4, 8 threads) for comparative analysis.



