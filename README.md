# Student Management System (C++ Data Structures + C# Bridge & UI)

مشروع هياكل بيانات وخوارزميات متكامل بلغة **C++** مربوط بواجهة **C# (WPF/WinForms)** عبر طبقة ربط (`StudentBridge` / `ExportedApi`).

## هياكل البيانات المطبقة في C++
- **Linked List** (`LinkedList.h/.cpp`)
- **Stack & Queue** (`Stack.h/.cpp`, `Queue.h/.cpp`)
- **Binary Search Tree (BST)** (`BST.h/.cpp`)
- **Hash Table** (`StudentHashTable.h/.cpp`)
- **Graph** (`CourseGraph.h/.cpp`)
- **Sorting & Searching Algorithms** (`Sort.h/.cpp`, `Search.h/.cpp`)

## البنية
- `StudentManagementCpp/` — محرك هياكل البيانات بلغة C++
- `StudentBridge/` — جسر الربط (Native/CLR Bridge)
- `StudentManagementUI/` — واجهة المستخدم بلغة C#
