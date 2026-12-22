// Sorting algorithms written from scratch. Each one sorts the vector in place.
#pragma once
#include <vector>

void insertionSort(std::vector<int>& a);  // O(n^2) average, O(n) if already sorted
void mergeSort(std::vector<int>& a);      // O(n log n) always, needs O(n) extra memory
void quickSort(std::vector<int>& a);      // O(n log n) average, O(n^2) worst case
void heapSort(std::vector<int>& a);       // O(n log n) always, O(1) extra memory
