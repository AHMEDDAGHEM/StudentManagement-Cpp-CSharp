#include "Search.h"

int sequentialSearchById(const Student* students, int count, int id) {
    if (!students || count <= 0) return -1;
    for (int i = 0; i < count; ++i) {
        if (students[i].id == id) return i;
    }
    return -1;
}

int binarySearchById(const Student* students, int count, int id) {
    if (!students || count <= 0) return -1;
    int left = 0, right = count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (students[mid].id == id) return mid;
        else if (students[mid].id < id) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}