#include "sorts.hpp"

#include <cstddef>
#include <utility>

using std::size_t;
using std::vector;

void insertionSort(vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        int value = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];  // shift bigger elements one place right
            --j;
        }
        a[j] = value;
    }
}

// Sorts a[lo, hi) using tmp as scratch space.
static void mergeRange(vector<int>& a, vector<int>& tmp, size_t lo, size_t hi) {
    if (hi - lo < 2) return;
    size_t mid = lo + (hi - lo) / 2;
    mergeRange(a, tmp, lo, mid);
    mergeRange(a, tmp, mid, hi);

    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = (a[j] < a[i]) ? a[j++] : a[i++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; ++k) a[k] = tmp[k];
}

void mergeSort(vector<int>& a) {
    vector<int> tmp(a.size());  // allocated once, not on every call
    mergeRange(a, tmp, 0, a.size());
}

// Sorts a[lo..hi] (both ends included). Uses Hoare partitioning.
static void quickRange(vector<int>& a, long lo, long hi) {
    while (lo < hi) {
        int pivot = a[lo + (hi - lo) / 2];  // middle pivot: sorted input stays fast
        long i = lo, j = hi;
        while (i <= j) {
            while (a[i] < pivot) ++i;
            while (a[j] > pivot) --j;
            if (i <= j) std::swap(a[i++], a[j--]);
        }
        // Recurse into the smaller part and loop on the larger one,
        // so the recursion depth is at most O(log n).
        if (j - lo < hi - i) {
            quickRange(a, lo, j);
            lo = i;
        } else {
            quickRange(a, i, hi);
            hi = j;
        }
    }
}

void quickSort(vector<int>& a) {
    quickRange(a, 0, static_cast<long>(a.size()) - 1);
}

// Moves a[root] down until the max-heap property holds in a[0, size).
static void siftDown(vector<int>& a, size_t root, size_t size) {
    while (2 * root + 1 < size) {
        size_t child = 2 * root + 1;
        if (child + 1 < size && a[child + 1] > a[child]) ++child;
        if (a[root] >= a[child]) return;
        std::swap(a[root], a[child]);
        root = child;
    }
}

void heapSort(vector<int>& a) {
    for (size_t i = a.size() / 2; i-- > 0;) siftDown(a, i, a.size());
    for (size_t end = a.size(); end > 1; --end) {
        std::swap(a[0], a[end - 1]);  // largest element goes to the end
        siftDown(a, 0, end - 1);
    }
}
