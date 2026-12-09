#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include "StudentManager.h"

using namespace std;

void safePrint(const char* str) {
    if (str) cout << str;
    else cout << "(null)";
}

void printStudent(const Student& s) {
    cout << "ID: " << s.id
        << " | Name: "; safePrint(s.name);
    cout << " | Major: "; safePrint(s.major);
    cout << " | GPA: " << s.gpa << "\n";
}

void printStudentList(Student* arr, int count, const char* title) {
    cout << "\n===== " << title << " (" << count << ") =====\n";
    if (!arr || count == 0) {
        cout << "No students found.\n";
        return;
    }
    for (int i = 0; i < count; ++i) {
        printStudent(arr[i]);
    }
    cout << "---------------------------\n";
}

// دالة قراءة النصوص ديناميكياً
char* readDynamicString(const char* prompt) {
    cout << prompt;
    if (cin.peek() == '\n') cin.ignore();

    int capacity = 10;
    int len = 0;
    char* str = new char[capacity];
    char c;

    while (cin.get(c)) {
        if (c == '\n') break;
        if (len == capacity - 1) {
            capacity *= 2;
            char* newStr = new char[capacity];
            for (int i = 0; i < len; i++) newStr[i] = str[i];
            delete[] str;
            str = newStr;
        }
        str[len++] = c;
    }
    str[len] = '\0';
    return str;
}

void showMenu() {
    cout << "\n========================================\n";
    cout << "    STUDENT MANAGEMENT SYSTEM           \n";
    cout << "========================================\n";
    cout << " [1] Add Student         [2] Update Student\n";
    cout << " [3] Delete Student      [4] Undo Last Action\n";
    cout << " [5] Show All Students   [6] Search (Seq/Bin)\n";
    cout << " [7] Sort (ID/GPA)       [8] Queue: Enqueue\n";
    cout << " [9] Queue: Process      [10] Queue: Snapshot\n";
    cout << " [11] Graph: Add Prereq  [12] Graph: Show Prereqs\n";
    cout << " [13] Exit\n";
    cout << "Select Option: ";
}

int main() {
    StudentManager manager;
    int choice = -1;

    // تهيئة تجريبية
    manager.addCoursePrerequisite("CS102", "CS101");

    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            while (cin.get() != '\n');
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 13) {
            cout << "Exiting...\n";
            break;
        }

        switch (choice) {
        case 1: { // Add
            int id; double gpa;
            cout << ">> Add New Student\n";
            cout << "Enter ID: "; cin >> id;
            char* name = readDynamicString("Enter Name: ");
            char* major = readDynamicString("Enter Major: ");
            cout << "Enter GPA: "; cin >> gpa;

            Student s;
            s.id = id; s.gpa = gpa;
            s.name = name; s.major = major;
            manager.addStudent(s);

            delete[] name;
            delete[] major;
            cout << "Success: Student added.\n";
            break;
        }
        case 2: { // Update
            int id; double gpa;
            cout << ">> Update Student\n";
            cout << "Enter ID: "; cin >> id;
            char* name = readDynamicString("New Name: ");
            char* major = readDynamicString("New Major: ");
            cout << "New GPA: "; cin >> gpa;

            if (manager.updateStudent(id, name, major, gpa))
                cout << "Success: Updated.\n";
            else
                cout << "Error: Not found.\n";

            delete[] name;
            delete[] major;
            break;
        }
        case 3: { // Delete
            int id;
            cout << ">> Delete Student\n";
            cout << "Enter ID: "; cin >> id;
            if (manager.deleteStudent(id)) cout << "Success: Deleted.\n";
            else cout << "Error: Not found.\n";
            break;
        }
        case 4: { // Undo
            if (manager.undoLastOperation()) cout << "Undo successful.\n";
            else cout << "Nothing to undo.\n";
            break;
        }
        case 5: { // Show All
            int count = 0;
            Student* arr = manager.getAllStudents(count);
            printStudentList(arr, count, "All Students");
            if (arr) {
                for (int i = 0; i < count; i++) {
                    delete[] arr[i].name;
                    delete[] arr[i].major;
                }
                delete[] arr;
            }
            break;
        }
        case 6: { // Search
            int id;
            cout << "Enter ID: "; cin >> id;
            int seqIdx = manager.searchByIdSequential(id);
            int binIdx = manager.searchByIdBinary(id);
            Student* direct = manager.findStudent(id);

            cout << "Seq Index: " << seqIdx << " | Bin Index: " << binIdx << "\n";
            cout << "Direct Find: ";
            if (direct) printStudent(*direct);
            else cout << "Not found.\n";
            break;
        }
        case 7: { // Sort
            int s;
            cout << "1.ID 2.GPA: "; cin >> s;
            int count = 0;
            Student* sorted = (s == 1) ? manager.sortByIdSelection(count) : manager.sortByGpaQuick(count);
            if (sorted) {
                printStudentList(sorted, count, "Sorted List");
                for (int i = 0; i < count; i++) {
                    delete[] sorted[i].name;
                    delete[] sorted[i].major;
                }
                delete[] sorted;
            }
            break;
        }
        case 8: { // Enqueue
            int id;
            cout << "Enter ID: "; cin >> id;
            // التصحيح: استخدام readDynamicString وتمرير المعاملين
            char* reason = readDynamicString("Reason: ");
            manager.enqueueStudent(id, reason);
            delete[] reason;
            cout << "Enqueued.\n";
            break;
        }
        case 9: { // Process Queue
            QueueEntry temp;
            cout << "Processing...\n";
            // التصحيح: استخدام كائن temp وليس int
            while (manager.dequeueStudent(temp)) {
                cout << "Processed ID: " << temp.id << ", Reason: ";
                safePrint(temp.reason); cout << "\n";
                delete[] temp.reason; // مسؤولية الحذف
            }
            cout << "Done.\n";
            break;
        }
        case 10: { // Snapshot
            int count = 0;
            QueueEntry* snap = manager.getQueueSnapshot(count);
            cout << "Snapshot (" << count << "):\n";
            if (snap) {
                for (int i = 0; i < count; i++) {
                    cout << snap[i].id << ": ";
                    safePrint(snap[i].reason); cout << "\n";
                    delete[] snap[i].reason;
                }
                delete[] snap;
            }
            break;
        }
        case 11: { // Graph Add
            char* c = readDynamicString("Course: ");
            char* p = readDynamicString("Prereq: ");
            manager.addCoursePrerequisite(c, p);
            cout << "Added.\n";
            delete[] c; delete[] p;
            break;
        }
        case 12: { // Graph Show
            char* c = readDynamicString("Course: ");
            PrereqNode* head = manager.getCoursePrerequisites(c);
            cout << "Prereqs: ";
            while (head) {
                cout << head->courseCode.c_str() << " -> ";
                head = head->next;
            }
            cout << "END\n";
            delete[] c;
            break;
        }
        }
    }
    return 0;
}