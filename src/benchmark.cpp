#include "../include/benchmark.h"

#include <iomanip>
#include <iostream>

void Benchmark::startTimer() {
    startTime = std::chrono::high_resolution_clock::now();
}

double Benchmark::stopTimerMs() const {
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
    return elapsed.count();
}

void Benchmark::printBenchmarkTable(const BenchmarkResult results[], int count) {
    if (results == nullptr || count <= 0) {
        cout << "(No benchmark results to display)\n";
        return;
    }

    cout << "\n"
         << std::left << std::setw(26) << "Algorithm"
         << std::right << std::setw(8) << "n"
         << std::setw(14) << "Comparisons"
         << std::setw(10) << "Swaps"
         << std::setw(12) << "Time (ms)"
         << "  " << std::left << std::setw(12) << "Big-O" << "\n"
         << string(84, '-') << "\n";

    cout << std::fixed << std::setprecision(4);
    for (int i = 0; i < count; ++i) {
        cout << std::left << std::setw(26) << results[i].algoName
             << std::right << std::setw(8) << results[i].n
             << std::setw(14) << results[i].comparisons
             << std::setw(10) << results[i].swaps
             << std::setw(12) << results[i].timeMs
             << "  " << std::left << std::setw(12) << results[i].bigO << "\n";
    }
}
