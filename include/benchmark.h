#pragma once

#include <chrono>
#include <string>

using namespace std;

struct BenchmarkResult {
    string algoName;
    int n;
    long long comparisons;
    long long swaps;
    double timeMs;
    string bigO;
};

class Benchmark {
private:
    std::chrono::high_resolution_clock::time_point startTime;

public:
    // Time: O(1) | Space: O(1)
    void startTimer();
    double stopTimerMs() const;

    // Time: O(count) | Space: O(1)
    static void printBenchmarkTable(const BenchmarkResult results[], int count);
};
