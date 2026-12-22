// Compares every algorithm with std::sort on edge cases and random data.
#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../src/sorts.hpp"

int main() {
    using Vec = std::vector<int>;
    std::vector<Vec> cases = {{}, {1}, {2, 1}, {1, 2, 3}, {3, 2, 1}, {5, 5, 5, 5}, {-3, 0, -7, 9, 0}};
    std::mt19937 rng(7);
    for (int n = 0; n < 300; ++n) {
        Vec v(n);
        for (int& x : v) x = static_cast<int>(rng() % 100) - 50;  // many duplicates
        cases.push_back(v);
    }

    const std::vector<std::pair<std::string, void (*)(Vec&)>> algorithms = {
        {"insertion", insertionSort}, {"merge", mergeSort}, {"quick", quickSort}, {"heap", heapSort}};
    int failures = 0;
    for (const auto& [name, sortFn] : algorithms) {
        int bad = 0;
        for (const Vec& input : cases) {
            Vec got = input, want = input;
            sortFn(got);
            std::sort(want.begin(), want.end());
            if (got != want) ++bad;
        }
        std::cout << (bad ? "FAIL " : "PASS ") << name << " (" << cases.size() << " cases)\n";
        failures += bad;
    }
    return failures ? 1 : 0;
}
