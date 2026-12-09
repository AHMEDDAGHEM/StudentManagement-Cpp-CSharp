#define _CRT_SECURE_NO_WARNINGS 
#include "StudentManager.h"
#include <cstdio>
#include <iostream>

using namespace std;

// ==========================================
// 1. œÊ«· „”«⁄œ… (Helpers)
// ==========================================
char* managerStrDup(const char* src) {
    if (!src) return nullptr;
    int len = 0; while (src[len]) len++;
    char* d = new char[len + 1];
    for (int i = 0; i <= len; i++) d[i] = src[i];
    return d;
}

char* makeLogId(const char* msg, int id) {
    char* buffer = new char[100];
    sprintf(buffer, "%s %d", msg, id);
    return buffer;
}

char* makeLogStr(const char* fmt, const char* s1, const char* s2) {
    char* buffer = new char[200];
    sprintf(buffer, fmt, s1, s2);
    return buffer;
}

// ==========================================
// 2.  ‰›Ì– UndoStack ( „ «·≈’·«Õ Â‰«)
// ==========================================
UndoStack::~UndoStack() {
    while (topNode != nullptr) {
        UndoNode* temp = topNode;
        topNode = topNode->next;
        if (temp->record.data.name) delete[] temp->record.data.name;
        if (temp->record.data.major) delete[] temp->record.data.major;
        delete temp;
    }
}

void UndoStack::push(const UndoRecord& rec) {
    UndoNode* newNode = new UndoNode;
    newNode->record.type = rec.type;
    newNode->record.data.id = rec.data.id;
    newNode->record.data.gpa = rec.data.gpa;
    newNode->record.data.name = managerStrDup(rec.data.name);
    newNode->record.data.major = managerStrDup(rec.data.major);
    newNode->next = topNode;
    topNode = newNode;
}

// «·≈’·«Õ «·Ã–—Ì ··Œÿ√ C4716
bool UndoStack::pop(UndoRecord& out) {
    if (topNode == nullptr) {
        return false; // «·„”«— «·√Ê·
    }
    UndoNode* temp = topNode;
    out = temp->record;
    topNode = topNode->next;
    delete temp;
    return true; // «·„”«— «·À«‰Ì (ﬂ«‰ „›ﬁÊœ« √Ê €Ì— Ê«÷Õ)
}

bool UndoStack::empty() const {
    return topNode == nullptr;
}

// ==========================================
// 3.  ‰›Ì– StudentManager
// ==========================================
StudentManager::StudentManager() : hashTable(101) {}
StudentManager::~StudentManager() {}

Student* StudentManager::listToArray(int& outCount) {
    int count = 0;
    studentList.traverse([&count](const Student& s) { count++; });
    outCount = count;
    if (count == 0) return nullptr;
    Student* arr = new Student[count];
    int i = 0;
    studentList.traverse([&](const Student& s) {
        arr[i].id = s.id; arr[i].gpa = s.gpa;
        arr[i].name = managerStrDup(s.name);
        arr[i].major = managerStrDup(s.major);
        i++;
        });
    return arr;
}

bool StudentManager::addStudent(const Student& s) {
    if (hashTable.find(s.id) != nullptr) return false;
    studentList.addFront(s); studentTree.insert(s); hashTable.insert(s);
    char* log = makeLogId("Added ID", s.id); history.push(log); delete[] log;
    UndoRecord rec; rec.type = ActionType::Add; rec.data = s; undoStack.push(rec);
    return true;
}

bool StudentManager::updateStudent(int id, const char* name, const char* major, double gpa) {
    Student* s = studentList.findById(id);
    if (!s) return false;
    if (s->name) delete[] s->name; if (s->major) delete[] s->major;
    s->name = managerStrDup(name); s->major = managerStrDup(major); s->gpa = gpa;
    hashTable.insert(*s);
    Student* t = studentTree.search(id);
    if (t) {
        if (t->name) delete[] t->name; if (t->major) delete[] t->major;
        t->name = managerStrDup(name); t->major = managerStrDup(major); t->gpa = gpa;
    }
    char* log = makeLogId("Updated ID", id); history.push(log); delete[] log;
    return true;
}

bool StudentManager::deleteStudent(int id) {
    Student* ex = hashTable.find(id); if (!ex) return false;
    UndoRecord rec; rec.type = ActionType::Delete; rec.data = *ex;
    studentList.removeById(id); studentTree.remove(id); hashTable.remove(id);
    char* log = makeLogId("Deleted ID", id); history.push(log); delete[] log;
    undoStack.push(rec);
    return true;
}

bool StudentManager::undoLastOperation() {
    UndoRecord rec; if (!undoStack.pop(rec)) return false;
    char* log = nullptr;
    if (rec.type == ActionType::Add) {
        studentList.removeById(rec.data.id); studentTree.remove(rec.data.id); hashTable.remove(rec.data.id);
        log = makeLogId("Undo ADD ID", rec.data.id);
    }
    else {
        studentList.addFront(rec.data); studentTree.insert(rec.data); hashTable.insert(rec.data);
        log = makeLogId("Undo DELETE ID", rec.data.id);
    }
    if (log) { history.push(log); delete[] log; }
    if (rec.data.name) delete[] rec.data.name;
    if (rec.data.major) delete[] rec.data.major;
    return true;
}

Student* StudentManager::findStudent(int id) { return hashTable.find(id); }
Student* StudentManager::getAllStudents(int& c) { return listToArray(c); }
int StudentManager::searchByIdSequential(int id) {
    int c; Student* a = listToArray(c); int r = sequentialSearchById(a, c, id);
    for (int i = 0;i < c;i++) { delete[] a[i].name; delete[] a[i].major; } delete[] a; return r;
}
int StudentManager::searchByIdBinary(int id) {
    int c; Student* a = listToArray(c); selectionSortById(a, c); int r = binarySearchById(a, c, id);
    for (int i = 0;i < c;i++) { delete[] a[i].name; delete[] a[i].major; } delete[] a; return r;
}
Student* StudentManager::sortByIdSelection(int& c) { Student* a = listToArray(c); selectionSortById(a, c); return a; }
Student* StudentManager::sortByGpaQuick(int& c) { Student* a = listToArray(c); quickSortByGpa(a, c); return a; }

void StudentManager::enqueueStudent(int id, const char* r) {
    waitQueue.enqueue(id, r);
    char* log = makeLogId("Enqueued ID", id); history.push(log); delete[] log;
}
bool StudentManager::dequeueStudent(QueueEntry& out) {
    if (waitQueue.dequeue(out)) {
        char* log = makeLogId("Dequeued ID", out.id); history.push(log); delete[] log;
        return true;
    }
    return false;
}
bool StudentManager::isQueueEmpty() const { return waitQueue.empty(); }
QueueEntry* StudentManager::getQueueSnapshot(int& c) const { return waitQueue.snapshot(c); }
char** StudentManager::getHistory(int& outCount) { return history.toArray(outCount); }

void StudentManager::addCoursePrerequisite(const char* c, const char* p) {
    courseGraph.addPrerequisite(c, p);
    char* log = makeLogStr("Prereq added: %s -> %s", p, c); history.push(log); delete[] log;
}
PrereqNode* StudentManager::getCoursePrerequisites(const char* c) const { return courseGraph.getPrerequisites(c); }