#include "Sort.h"

// ==========================================
// دالة مساعدة للتبديل (Manual Swap)
// ==========================================
void manualSwap(Student& a, Student& b) {
    Student temp = a;
    a = b;
    b = temp;
}

// ==========================================
// 1. فرز الاختيار (Selection Sort) - تصاعدي حسب ID
// ==========================================
void selectionSortById(Student* arr, int n) {
    if (n <= 1) return;

    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        // البحث عن أصغر عنصر في الجزء المتبقي
        for (int j = i + 1; j < n; ++j) {
            if (arr[j].id < arr[minIdx].id) {
                minIdx = j;
            }
        }
        // التبديل إذا وجدنا عنصراً أصغر
        if (minIdx != i) {
            manualSwap(arr[i], arr[minIdx]);
        }
    }
}

// ==========================================
// 2. الفرز السريع (Quick Sort) - تنازلي حسب GPA
// ==========================================

// دالة التقسيم والترتيب (Partition Logic)
void quickSortGpaHelper(Student* arr, int left, int right) {
    if (left >= right) return;

    // اختيار المحور (Pivot): هنا نختار العنصر الأخير
    double pivot = arr[right].gpa;

    int i = left - 1; // مؤشر للعناصر الأكبر من المحور (لأن الترتيب تنازلي)

    for (int j = left; j < right; ++j) {
        // المقارنة: نريد المعدلات الأكبر في البداية (Desc)
        if (arr[j].gpa > pivot) {
            ++i;
            manualSwap(arr[i], arr[j]);
        }
    }
    // وضع المحور في مكانه الصحيح
    manualSwap(arr[i + 1], arr[right]);

    int partitionIndex = i + 1;

    // استدعاء تعاودي للجزء الأيمن والأيسر
    quickSortGpaHelper(arr, left, partitionIndex - 1);
    quickSortGpaHelper(arr, partitionIndex + 1, right);
}

// دالة الواجهة
void quickSortByGpa(Student* arr, int n) {
    if (n <= 1) return;
    quickSortGpaHelper(arr, 0, n - 1);
}