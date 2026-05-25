#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include "SortingLab.h"

int main() {
    // Required N variations from handout
    std::vector<int> sizes = {10, 100, 1000, 5000, 10000, 20000, 50000};
    
    // Seed and generate uniform pseudo-random distributions
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100000);

    std::cout << "\n====================================================== PERFORMANCE ASSESSMENT DATA ======================================================\n\n";
    
    // Print Table Headers to match requested form 
    std::cout << std::setw(8)  << "N" << " | "
              << std::setw(25) << "Bubble Sort" << " | "
              << std::setw(25) << "Selection Sort" << " | "
              << std::setw(25) << "Insertion Sort" << " | "
              << std::setw(25) << "Heap Sort (STL)" << " |\n";
              
    std::cout << std::setw(8)  << "" << " | "
              << std::setw(12) << "Comp." << std::setw(13) << "Exch." << " | "
              << std::setw(12) << "Comp." << std::setw(13) << "Exch." << " | "
              << std::setw(12) << "Comp." << std::setw(13) << "Exch." << " | "
              << std::setw(12) << "Comp." << std::setw(13) << "Exch." << " |\n";
              
    std::cout << std::string(118, '-') << "\n";

    // Loop through each value of N
    for (int N : sizes) {
        // Generate uniform master array configuration per batch step
        std::vector<int> masterData(N);
        for (int i = 0; i < N; ++i) {
            masterData[i] = dist(gen);
        }

        // Run tests across all variations
        SortingMetrics bubbleM    = runBubbleSort(masterData);
        SortingMetrics selectionM = runSelectionSort(masterData);
        SortingMetrics insertionM = runInsertionSort(masterData);
        SortingMetrics heapM      = runHeapSortSTL(masterData);

        // Format data into standard output table columns
        std::cout << std::setw(8)  << N << " | "
                  << std::setw(12) << bubbleM.comparisons    << std::setw(13) << bubbleM.exchanges    << " | "
                  << std::setw(12) << selectionM.comparisons << std::setw(13) << selectionM.exchanges << " | "
                  << std::setw(12) << insertionM.comparisons << std::setw(13) << insertionM.exchanges << " | "
                  << std::setw(12) << heapM.comparisons      << std::setw(13) << heapM.exchanges      << " |\n";
    }
    
    std::cout << std::string(118, '-') << "\n\n";

    // Extra Credit: High-precision execution duration summary
    std::cout << "====================================================== EXTRA CREDIT: EXECUTION TIMES =====================================================\n\n";
    std::cout << std::setw(8) << "N" << " | "
              << std::setw(15) << "Bubble (s)" << " | "
              << std::setw(15) << "Selection (s)" << " | "
              << std::setw(15) << "Insertion (s)" << " | "
              << std::setw(15) << "Heap STL (s)" << " |\n";
    std::cout << std::string(82, '-') << "\n";

    for (int N : sizes) {
        std::vector<int> masterData(N);
        for (int i = 0; i < N; ++i) masterData[i] = dist(gen);

        double tBubble = runBubbleSort(masterData).executionTime;
        double tSelect = runSelectionSort(masterData).executionTime;
        double tInsert = runInsertionSort(masterData).executionTime;
        double tHeap   = runHeapSortSTL(masterData).executionTime;

        std::cout << std::setw(8) << N << " | "
                  << std::fixed << std::setprecision(5)
                  << std::setw(15) << tBubble << " | "
                  << std::setw(15) << tSelect << " | "
                  << std::setw(15) << tInsert << " | "
                  << std::setw(15) << tHeap   << " |\n";
    }
    std::cout << std::string(82, '-') << "\n";

    return 0;
}