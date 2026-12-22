# Sorting Algorithms Benchmark

A simple C project for implementing and benchmarking different sorting algorithms.

## Overview

This project is a **base model** for studying sorting algorithms and comparing their execution times.

The algorithms are implemented in a simple and straightforward way, focusing on understanding their logic and behavior rather than achieving maximum performance or memory efficiency.

## Implemented Algorithms

- Selection Sort
- Bubble Sort
- Insertion Sort
- Merge Sort
- Quick Sort

## Features

- Takes an array of numbers from user input.
- Implements multiple sorting algorithms.
- Measures execution time using Windows High-Resolution Performance Counters (`QueryPerformanceCounter`).
- Provides a basic performance comparison between algorithms.

## Requirements

- Windows
- GCC or another compatible C compiler
- Windows API (`windows.h`)

## Compilation

Using GCC:

```bash
gcc main.c -o sorting_benchmark.exe
```

## Usage

Run the executable and enter the array elements separated by spaces.

Enter `0.001` when you have finished entering the elements.

The program will execute each sorting algorithm and display its execution time.

## Project Goals

- Understand how different sorting algorithms work.
- Practice implementing algorithms in C.
- Explore algorithmic time complexity.
- Learn basic benchmarking and performance measurement.
- Build a foundation for future optimization and improvements.

## Notes

This project is an educational starting point, not a collection of optimized sorting implementations.

The measured execution times may vary depending on input size, input distribution, compiler optimizations, and system conditions.

Further improvements and optimizations may be introduced in future versions.
