#ifndef SORTING_LAB_H
#define SORTING_LAB_H

#include <vector>

// Structure to hold the performance metrics
struct SortingMetrics {
    long long comparisons = 0;
    long long exchanges = 0;
    double executionTime = 0.0; // In seconds
};

// Wrapper structure to accurately count STL Heap Sort operations
struct HeapElement {
    int value;
    static long long* compCount;
    static long long* exchCount;

    bool operator<(const HeapElement& other) const {
        if (compCount) (*compCount)++;
        return value < other.value;
    }

    // Assignment operator tracks exchanges/moves inside STL containers
    HeapElement& operator=(const HeapElement& other) {
        if (this != &other) {
            value = other.value;
            if (exchCount) (*exchCount)++;
        }
        return *this;
    }
};

// Function declarations for the required sorting techniques
SortingMetrics runBubbleSort(std::vector<int> data);
SortingMetrics runSelectionSort(std::vector<int> data);
SortingMetrics runInsertionSort(std::vector<int> data);
SortingMetrics runHeapSortSTL(std::vector<int> data);

#endif // SORTING_LAB_H