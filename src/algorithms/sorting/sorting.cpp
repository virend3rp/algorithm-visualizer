#include "sorting.hpp"

// ---------- Bubble Sort ----------
void bubble_sort(std::vector<int> arr, StepCallback cb) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            SortStep step;
            step.array = arr;
            step.compare_a = j;
            step.compare_b = j + 1;
            step.is_swap = false;
            step.label = "Comparing [" + std::to_string(j) + "] and [" + std::to_string(j+1) + "]";
            cb(step);

            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                SortStep swap_step;
                swap_step.array = arr;
                swap_step.compare_a = j;
                swap_step.compare_b = j + 1;
                swap_step.is_swap = true;
                swap_step.label = "Swapping [" + std::to_string(j) + "] and [" + std::to_string(j+1) + "]";
                cb(swap_step);
            }
        }
    }
    // Final sorted state
    SortStep done;
    done.array = arr;
    done.label = "Sorted!";
    cb(done);
}

// ---------- Merge Sort ----------
static void merge(std::vector<int>& arr, int l, int m, int r, StepCallback cb) {
    std::vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    std::vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;
    while (i < (int)left.size() && j < (int)right.size()) {
        SortStep step;
        step.array = arr;
        step.compare_a = l + i;
        step.compare_b = m + 1 + j;
        step.label = "Merging: comparing positions " + std::to_string(l+i) + " and " + std::to_string(m+1+j);
        cb(step);

        if (left[i] <= right[j]) arr[k++] = left[i++];
        else arr[k++] = right[j++];

        SortStep place;
        place.array = arr;
        place.compare_a = k - 1;
        place.is_swap = true;
        place.label = "Placing at position " + std::to_string(k-1);
        cb(place);
    }
    while (i < (int)left.size()) { arr[k++] = left[i++]; }
    while (j < (int)right.size()) { arr[k++] = right[j++]; }
}

static void merge_sort_helper(std::vector<int>& arr, int l, int r, StepCallback cb) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    merge_sort_helper(arr, l, m, cb);
    merge_sort_helper(arr, m + 1, r, cb);
    merge(arr, l, m, r, cb);
}

void merge_sort(std::vector<int> arr, StepCallback cb) {
    merge_sort_helper(arr, 0, arr.size() - 1, cb);
    SortStep done;
    done.array = arr;
    done.label = "Sorted!";
    cb(done);
}

// ---------- Quick Sort ----------
static int partition(std::vector<int>& arr, int low, int high, StepCallback cb) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        SortStep step;
        step.array = arr;
        step.compare_a = j;
        step.compare_b = high;
        step.label = "Pivot=" + std::to_string(pivot) + ", comparing [" + std::to_string(j) + "]";
        cb(step);

        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
            SortStep swap_step;
            swap_step.array = arr;
            swap_step.compare_a = i;
            swap_step.compare_b = j;
            swap_step.is_swap = true;
            swap_step.label = "Swapping [" + std::to_string(i) + "] and [" + std::to_string(j) + "]";
            cb(swap_step);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

static void quick_sort_helper(std::vector<int>& arr, int low, int high, StepCallback cb) {
    if (low < high) {
        int pi = partition(arr, low, high, cb);
        quick_sort_helper(arr, low, pi - 1, cb);
        quick_sort_helper(arr, pi + 1, high, cb);
    }
}

void quick_sort(std::vector<int> arr, StepCallback cb) {
    quick_sort_helper(arr, 0, arr.size() - 1, cb);
    SortStep done;
    done.array = arr;
    done.label = "Sorted!";
    cb(done);
}
