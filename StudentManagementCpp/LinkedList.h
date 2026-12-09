#pragma once

#include "Student.h"
#include <iostream>

using namespace std;

// عقدة في القائمة المرتبطة
struct StudentNode {
    Student data;       // بيانات الطالب
    StudentNode* next;  // مؤشر للعقدة التالية

    // البناء: ينسخ البيانات يدوياً (Deep Copy)
    StudentNode(const Student& s);

    // الهدم: ينظف الذاكرة المحجوزة للنصوص
    ~StudentNode();
};

// قائمة مرتبطة أحادية للطلاب
class StudentLinkedList {
private:
    StudentNode* head; // رأس القائمة

public:
    StudentLinkedList();
    ~StudentLinkedList();

    void addFront(const Student& s);  // إضافة في بداية القائمة
    bool removeById(int id);          // حذف حسب ID
    Student* findById(int id);        // إيجاد حسب ID

    // دالة للمرور على جميع العناصر (Template)
    // نمرر الدالة كـ Template لطباعة البيانات أو معالجتها
    template<typename Func>
    void traverse(Func f) const {
        StudentNode* cur = head;
        while (cur != nullptr) {
            f(cur->data);
            cur = cur->next;
        }
    }
};