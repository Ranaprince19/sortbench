// Usage: sortbench <algorithm> <size> <pattern> [repeats]
// Prints one CSV line: algorithm,pattern,size,median_ms
#include <algorithm>
#include <chrono>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

#include "sorts.hpp"

using std::string;
using std::vector;

static vector<int> makeInput(size_t n, const string& pattern) {
    vector<int> v(n);
    std::mt19937 rng(42);  // fixed seed: every algorithm gets the same data
    std::uniform_int_distribution<int> dist(0, 1000000000);
    for (int& x : v) x = dist(rng);
    if (pattern == "sorted") std::sort(v.begin(), v.end());
    if (pattern == "reversed") std::sort(v.rbegin(), v.rend());
    return v;
}

int main(int argc, char** argv) {
    const std::map<string, void (*)(vector<int>&)> algorithms = {
        {"insertion", insertionSort},
        {"merge", mergeSort},
        {"quick", quickSort},
        {"heap", heapSort},
        {"std", [](vector<int>& a) { std::sort(a.begin(), a.end()); }},
    };

    if (argc < 4 || argc > 5) {
        std::cerr << "usage: sortbench <insertion|merge|quick|heap|std> <size> "
                     "<random|sorted|reversed> [repeats]\n";
        return 2;
    }
    const string name = argv[1], pattern = argv[3];
    long size = 0, repeats = 5;
    try {
        size = std::stol(argv[2]);
        if (argc == 5) repeats = std::stol(argv[4]);
    } catch (const std::exception&) {
        std::cerr << "error: size and repeats must be numbers\n";
        return 2;
    }
    const auto it = algorithms.find(name);
    if (it == algorithms.end()) {
        std::cerr << "error: unknown algorithm '" << name << "'\n";
        return 2;
    }
    if (pattern != "random" && pattern != "sorted" && pattern != "reversed") {
        std::cerr << "error: unknown pattern '" << pattern << "'\n";
        return 2;
    }
    if (size < 0 || repeats < 1) {
        std::cerr << "error: size must be >= 0 and repeats >= 1\n";
        return 2;
    }

    const vector<int> input = makeInput(static_cast<size_t>(size), pattern);
    vector<double> times;
    for (long r = 0; r < repeats; ++r) {
        vector<int> data = input;  // copy outside the timed section
        const auto start = std::chrono::steady_clock::now();
        it->second(data);
        const auto stop = std::chrono::steady_clock::now();
        if (!std::is_sorted(data.begin(), data.end())) {
            std::cerr << "error: " << name << " produced unsorted output\n";
            return 1;
        }
        times.push_back(std::chrono::duration<double, std::milli>(stop - start).count());
    }
    std::sort(times.begin(), times.end());
    std::cout << name << ',' << pattern << ',' << size << ',' << times[times.size() / 2] << '\n';
}
