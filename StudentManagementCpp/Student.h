#pragma once

// إزالة المكتبات القياسية
// #include <string>
// #include <vector>

struct Student {
    int id;
    char* name;     // استبدال string
    char* major;    // استبدال string
    double gpa;

    // إزالة vector<string> courses واستبدالها إذا لزم الأمر بمصفوفة
    // للتبسيط سنتركها فارغة أو يمكن إضافتها لاحقاً
};