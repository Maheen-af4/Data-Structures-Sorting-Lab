#include "SortingLab.h"
#include <chrono>
#include <algorithm>

// Static member definitions for Heap tracking
long long* HeapElement::compCount = nullptr;
long long* HeapElement::exchCount = nullptr;

SortingMetrics runBubbleSort(std::vector<int> data) {
    SortingMetrics metrics;
    int n = data.size();
    bool switched = true;
    
    auto startClock = std::chrono::high_resolution_clock::now();
    
    // Adapted from Lab Handout Logic
    for (int pass = 0; pass < n - 1 && switched; pass++) {
        switched = false;
        for (int j = 0; j < n - pass - 1; j++) {
            metrics.comparisons++; // Increment comparison count
            if (data[j] > data[j + 1]) {
                switched = true;
                // Swap elements and increment exchanges
                int hold = data[j];
                data[j] = data[j + 1];
                data[j + 1] = hold;
                metrics.exchanges++;
            }
        }
    }
    
    auto endClock = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endClock - startClock;
    metrics.executionTime = elapsed.count();
    
    return metrics;
}

SortingMetrics runSelectionSort(std::vector<int> data) {
    SortingMetrics metrics;
    int n = data.size();
    
    auto startClock = std::chrono::high_resolution_clock::now();
    
    // Adapted from Lab Handout Logic
    for (int a = 0; a < n; a++) {
        int key = a;
        for (int b = a + 1; b < n; b++) {
            metrics.comparisons++;
            if (data[b] < data[key]) {
                key = b;
            }
        }
        if (key > a) {
            int temp = data[a];
            data[a] = data[key];
            data[key] = temp;
            metrics.exchanges++;
        }
    }
    
    auto endClock = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endClock - startClock;
    metrics.executionTime = elapsed.count();
    
    return metrics;
}

SortingMetrics runInsertionSort(std::vector<int> data) {
    SortingMetrics metrics;
    int n = data.size();
    
    auto startClock = std::chrono::high_resolution_clock::now();
    
    // Adapted from Lab Handout Logic
    for (int k = 1; k < n; k++) {
        int y = data[k];
        int j = k - 1;
        
        // Loop tracks comparisons
        while (j >= 0) {
            metrics.comparisons++;
            if (y < data[j]) {
                data[j + 1] = data[j];
                metrics.exchanges++; // Element shifted down
                j--;
            } else {
                break;
            }
        }
        data[j + 1] = y;
    }
    
    auto endClock = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endClock - startClock;
    metrics.executionTime = elapsed.count();
    
    return metrics;
}

SortingMetrics runHeapSortSTL(std::vector<int> data) {
    SortingMetrics metrics;
    int n = data.size();
    if (n == 0) return metrics;

    // Convert raw integers into tracked Heap Elements
    std::vector<HeapElement> heapData(n);
    for (int i = 0; i < n; ++i) {
        heapData[i].value = data[i];
    }

    // Set up tracking hooks
    HeapElement::compCount = &metrics.comparisons;
    HeapElement::exchCount = &metrics.exchanges;

    auto startClock = std::chrono::high_resolution_clock::now();

    // Use C++ STL Heap Algorithms
    std::make_heap(heapData.begin(), heapData.end());
    std::sort_heap(heapData.begin(), heapData.end());

    auto endClock = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endClock - startClock;
    metrics.executionTime = elapsed.count();

    // Reset tracking hooks safely
    HeapElement::compCount = nullptr;
    HeapElement::exchCount = nullptr;

    return metrics;
}