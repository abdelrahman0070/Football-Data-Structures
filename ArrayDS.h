#pragma once
#include <iostream>
#include <functional>
#include <algorithm>
#include "Models.h"

using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int capacity; // getSize()
    int length;   // getLength()

    AnimStep* steps;
    int stepCount;
    int stepCap;

    void logStep(AnimAction act, int a = -1, int b = -1, int aux = -1) {
        if (stepCount == stepCap) {
            stepCap *= 2;
            AnimStep* tmp = new AnimStep[stepCap];
            for (int i = 0; i < stepCount; i++) tmp[i] = steps[i];
            delete[] steps;
            steps = tmp;
        }
        steps[stepCount++] = { act, a, b, aux };
    }

    int binaryRecHelper(int low, int high, int target, function<int(const T&)> key, AlgoStats& st) {
        if (low > high) return -1;
        int mid = low + (high - low) / 2;
        st.comparisons++;
        logStep(AnimAction::PIVOT, low, high, mid);

        int val = key(data[mid]);
        if (val == target) {
            logStep(AnimAction::FOUND, mid);
            return mid;
        }
        if (val < target) return binaryRecHelper(mid + 1, high, target, key, st);
        return binaryRecHelper(low, mid - 1, target, key, st);
    }

    void mergeParts(int l, int m, int r, function<int(const T&)> key, bool desc, AlgoStats& st) {
        int n1 = m - l + 1, n2 = r - m;
        T* L = new T[n1];
        T* R = new T[n2];
        for (int i = 0; i < n1; i++) L[i] = data[l + i];
        for (int j = 0; j < n2; j++) R[j] = data[m + 1 + j];

        int i = 0, j = 0, k = l;
        while (i < n1 && j < n2) {
            st.comparisons++;
            logStep(AnimAction::COMPARE, l + i, m + 1 + j);
            bool takeLeft = desc ? (key(L[i]) >= key(R[j])) : (key(L[i]) <= key(R[j]));
            if (takeLeft) data[k++] = L[i++];
            else { data[k++] = R[j++]; st.swaps++; }
            logStep(AnimAction::SHIFT, k - 1);
        }
        while (i < n1) { data[k++] = L[i++]; logStep(AnimAction::SHIFT, k - 1); }
        while (j < n2) { data[k++] = R[j++]; logStep(AnimAction::SHIFT, k - 1); }

        delete[] L;
        delete[] R;
    }

    void mergeSortRec(int l, int r, function<int(const T&)> key, bool desc, AlgoStats& st) {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        mergeSortRec(l, m, key, desc, st);
        mergeSortRec(m + 1, r, key, desc, st);
        mergeParts(l, m, r, key, desc, st);
    }

    int partitionLomuto(int low, int high, function<int(const T&)> key, bool desc, AlgoStats& st) {
        int pivotVal = key(data[high]);
        logStep(AnimAction::PIVOT, low, high, high);
        int i = low - 1;

        for (int j = low; j < high; j++) {
            st.comparisons++;
            logStep(AnimAction::COMPARE, j, high, high);
            bool cond = desc ? (key(data[j]) > pivotVal) : (key(data[j]) < pivotVal);
            if (cond) {
                i++;
                swap(data[i], data[j]);
                st.swaps++;
                logStep(AnimAction::SWAP, i, j, high);
            }
        }
        swap(data[i + 1], data[high]);
        st.swaps++;
        logStep(AnimAction::SWAP, i + 1, high, i + 1);
        return i + 1;
    }

    void quickSortRec(int low, int high, function<int(const T&)> key, bool desc, AlgoStats& st) {
        if (low < high) {
            int p = partitionLomuto(low, high, key, desc, st);
            quickSortRec(low, p - 1, key, desc, st);
            quickSortRec(p + 1, high, key, desc, st);
        }
    }

public:
    DynamicArray(int cap = 12) : capacity(cap), length(0), stepCount(0), stepCap(64) {
        data = new T[capacity];
        steps = new AnimStep[stepCap];
    }

    DynamicArray(const DynamicArray& other) {
        capacity = other.capacity; length = other.length;
        data = new T[capacity];
        for (int i = 0; i < length; i++) data[i] = other.data[i];

        stepCap = other.stepCap; stepCount = other.stepCount;
        steps = new AnimStep[stepCap];
        for (int i = 0; i < stepCount; i++) steps[i] = other.steps[i];
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data; delete[] steps;
            capacity = other.capacity; length = other.length;
            data = new T[capacity];
            for (int i = 0; i < length; i++) data[i] = other.data[i];

            stepCap = other.stepCap; stepCount = other.stepCount;
            steps = new AnimStep[stepCap];
            for (int i = 0; i < stepCount; i++) steps[i] = other.steps[i];
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; delete[] steps; }

    int getSize() const { return capacity; }
    int getLength() const { return length; }
    T& operator[](int idx) { return data[idx]; }
    const T& operator[](int idx) const { return data[idx]; }
    void update(int idx, const T& val) { if (idx >= 0 && idx < length) data[idx] = val; }

    void enlarge(int newCap) {
        if (newCap <= capacity) return;
        T* newData = new T[newCap];
        for (int i = 0; i < length; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCap;
    }

    void append(const T& item) {
        clearSteps();
        if (length == capacity) enlarge(capacity * 2);
        data[length] = item;
        logStep(AnimAction::FOUND, length);
        length++;
    }

    void insert(int idx, const T& item) {
        if (idx < 0 || idx > length) return;
        clearSteps();
        if (length == capacity) enlarge(capacity * 2);
        for (int i = length; i > idx; i--) {
            data[i] = data[i - 1];
            logStep(AnimAction::SHIFT, i - 1, i);
        }
        data[idx] = item;
        logStep(AnimAction::FOUND, idx);
        length++;
    }

    void erase(int idx) {
        if (idx < 0 || idx >= length) return;
        clearSteps();
        for (int i = idx; i < length - 1; i++) {
            data[i] = data[i + 1];
            logStep(AnimAction::SHIFT, i + 1, i);
        }
        length--;
    }

    void eraseUnordered(int idx) {
        if (idx < 0 || idx >= length) return;
        clearSteps();
        if (idx != length - 1) {
            swap(data[idx], data[length - 1]);
            logStep(AnimAction::SWAP, idx, length - 1);
        }
        length--;
    }

    void reverse() {
        clearSteps();
        for (int l = 0, r = length - 1; l < r; l++, r--) {
            swap(data[l], data[r]);
            logStep(AnimAction::SWAP, l, r);
        }
    }

    void merge(const DynamicArray<T>& other) {
        clearSteps();
        if (length + other.length > capacity) enlarge(length + other.length);
        for (int i = 0; i < other.length; i++) {
            data[length] = other.data[i];
            logStep(AnimAction::FOUND, length++);
        }
    }

    AlgoStats linearSearch(function<bool(const T&)> match) {
        clearSteps();
        AlgoStats st = { "Linear Search", "O(n)", "O(1)", true, 0, 0, -1 };
        for (int i = 0; i < length; i++) {
            st.comparisons++;
            logStep(AnimAction::COMPARE, i);
            if (match(data[i])) {
                st.foundIndex = i;
                logStep(AnimAction::FOUND, i);
                return st;
            }
        }
        return st;
    }

    AlgoStats binarySearchIter(int target, function<int(const T&)> key) {
        clearSteps();
        AlgoStats st = { "Binary Search (Iter)", "O(log n)", "O(1)", true, 0, 0, -1 };
        int low = 0, high = length - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            st.comparisons++;
            logStep(AnimAction::PIVOT, low, high, mid);
            if (key(data[mid]) == target) {
                st.foundIndex = mid;
                logStep(AnimAction::FOUND, mid);
                return st;
            }
            if (key(data[mid]) < target) low = mid + 1;
            else high = mid - 1;
        }
        return st;
    }

    AlgoStats binarySearchRec(int target, function<int(const T&)> key) {
        clearSteps();
        AlgoStats st = { "Binary Search (Rec)", "O(log n)", "O(log n)", true, 0, 0, -1 };
        st.foundIndex = binaryRecHelper(0, length - 1, target, key, st);
        return st;
    }

    AlgoStats firstOccurrence(int target, function<int(const T&)> key) {
        clearSteps();
        AlgoStats st = { "First Occurrence (BS)", "O(log n)", "O(1)", true, 0, 0, -1 };
        int low = 0, high = length - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            st.comparisons++;
            logStep(AnimAction::PIVOT, low, high, mid);
            if (key(data[mid]) == target) {
                st.foundIndex = mid;
                high = mid - 1;
            } else if (key(data[mid]) < target) low = mid + 1;
            else high = mid - 1;
        }
        if (st.foundIndex != -1) logStep(AnimAction::FOUND, st.foundIndex);
        return st;
    }

    AlgoStats bubbleSort(function<int(const T&)> key, bool desc = true) {
        clearSteps();
        AlgoStats st = { "Bubble Sort (Opt)", "O(n^2) | Best O(n)", "O(1)", true, 0, 0, -1 };
        for (int i = 0; i < length - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < length - i - 1; j++) {
                st.comparisons++;
                logStep(AnimAction::COMPARE, j, j + 1);
                bool outOfOrder = desc ? (key(data[j]) < key(data[j + 1])) : (key(data[j]) > key(data[j + 1]));
                if (outOfOrder) {
                    swap(data[j], data[j + 1]);
                    st.swaps++;
                    swapped = true;
                    logStep(AnimAction::SWAP, j, j + 1);
                }
            }
            if (!swapped) break;
        }
        return st;
    }

    AlgoStats selectionSort(function<int(const T&)> key, bool desc = true) {
        clearSteps();
        AlgoStats st = { "Selection Sort", "Theta(n^2)", "O(1)", false, 0, 0, -1 };
        for (int i = 0; i < length - 1; i++) {
            int bestIdx = i;
            for (int j = i + 1; j < length; j++) {
                st.comparisons++;
                logStep(AnimAction::COMPARE, bestIdx, j);
                bool better = desc ? (key(data[j]) > key(data[bestIdx])) : (key(data[j]) < key(data[bestIdx]));
                if (better) bestIdx = j;
            }
            if (bestIdx != i) {
                swap(data[i], data[bestIdx]);
                st.swaps++;
                logStep(AnimAction::SWAP, i, bestIdx);
            }
        }
        return st;
    }

    AlgoStats insertionSort(function<int(const T&)> key, bool desc = true) {
        clearSteps();
        AlgoStats st = { "Insertion Sort", "O(n^2) | Best O(n)", "O(1)", true, 0, 0, -1 };
        for (int i = 1; i < length; i++) {
            T current = data[i];
            int currentKey = key(current);
            int j = i - 1;
            while (j >= 0) {
                st.comparisons++;
                logStep(AnimAction::COMPARE, j, j + 1);
                bool shiftNeeded = desc ? (key(data[j]) < currentKey) : (key(data[j]) > currentKey);
                if (shiftNeeded) {
                    data[j + 1] = data[j];
                    st.swaps++;
                    logStep(AnimAction::SHIFT, j, j + 1);
                    j--;
                } else break;
            }
            data[j + 1] = current;
        }
        return st;
    }

    AlgoStats mergeSort(function<int(const T&)> key, bool desc = true) {
        clearSteps();
        AlgoStats st = { "Merge Sort", "Theta(n log n)", "O(n)", true, 0, 0, -1 };
        if (length > 1) mergeSortRec(0, length - 1, key, desc, st);
        return st;
    }

    AlgoStats quickSort(function<int(const T&)> key, bool desc = true) {
        clearSteps();
        AlgoStats st = { "Quick Sort (Lomuto)", "Theta(n log n) | O(n^2)", "O(log n)", false, 0, 0, -1 };
        if (length > 1) quickSortRec(0, length - 1, key, desc, st);
        return st;
    }

    void clearSteps() { stepCount = 0; }
    int getStepCount() const { return stepCount; }
    AnimStep getStep(int i) const { return steps[i]; }
};
