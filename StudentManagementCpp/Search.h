#pragma once
#include "Student.h"

// يجب أن تكون const لأننا لا نعدل البيانات أثناء البحث
int sequentialSearchById(const Student* students, int count, int id);
int binarySearchById(const Student* students, int count, int id);