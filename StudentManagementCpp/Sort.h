#pragma once

#include "Student.h"

// إزالة vector
// void selectionSortById(vector<Student>& arr);
// void quickSortByGpa(vector<Student>& arr);

// التواقيع الجديدة (مصفوفة + حجم)
void selectionSortById(Student* arr, int n);    // حسب ID تصاعدي
void quickSortByGpa(Student* arr, int n);       // حسب GPA تنازلي