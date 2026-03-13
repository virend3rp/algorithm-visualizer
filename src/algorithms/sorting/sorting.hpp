#pragma once
#include <vector>
#include <functional>

// A single step in a sort: which indices are being compared/swapped and the array state
struct SortStep {
    std::vector<int> array;
    int compare_a = -1;   // highlighted index A
    int compare_b = -1;   // highlighted index B
    bool is_swap = false;
    std::string label;
};

using StepCallback = std::function<void(SortStep)>;

// Each algorithm fills out steps via the callback instead of sorting in-place
// This cleanly separates logic from rendering

void bubble_sort(std::vector<int> arr, StepCallback cb);
void merge_sort(std::vector<int> arr, StepCallback cb);
void quick_sort(std::vector<int> arr, StepCallback cb);
