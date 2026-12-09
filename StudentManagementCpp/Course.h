#pragma once
#include <string>

using namespace std;

struct Course {
    string code;
    string name;
    int creditHours;

    // استبدال vector<int> بمصفوفة ديناميكية يدوية
    int* studentIds;     // مؤشر للمصفوفة
    int studentCount;    // العدد الحالي
    int capacity;        // السعة القصوى

    Course() : studentIds(nullptr), studentCount(0), capacity(0) {}

    // دالة لإضافة طالب (بديل push_back)
    void addStudent(int id) {
        if (studentCount == capacity) {
            // مضاعفة السعة عند الامتلاء
            int newCapacity = (capacity == 0) ? 5 : capacity * 2;
            int* newArr = new int[newCapacity];

            // نسخ البيانات القديمة
            for (int i = 0; i < studentCount; i++) {
                newArr[i] = studentIds[i];
            }

            delete[] studentIds; // حذف المصفوفة القديمة
            studentIds = newArr;
            capacity = newCapacity;
        }
        studentIds[studentCount++] = id;
    }

    // يجب استدعاؤها يدوياً عند انتهاء الكائن لتنظيف الذاكرة
    void cleanup() {
        delete[] studentIds;
        studentIds = nullptr;
        studentCount = 0;
        capacity = 0;
    }
};