#include "StudentHashTable.h"
#include <iostream>

// دوال مساعدة للنصوص
int hStrLen(const char* str) {
    if (!str) return 0;
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

void hStrCopy(char* dest, const char* src) {
    if (!src) return;
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

char* hStrDup(const char* src) {
    if (!src) return nullptr;
    int len = hStrLen(src);
    char* newStr = new char[len + 1];
    hStrCopy(newStr, src);
    return newStr;
}

void freeStudentData(Student& s) {
    if (s.name) {
        delete[] s.name;
        s.name = nullptr;
    }
    if (s.major) {
        delete[] s.major;
        s.major = nullptr;
    }
}

// التنفيذ
StudentHashTable::StudentHashTable(int cap) {
    capacity = cap;
    table = new StudentHashNode * [capacity];
    for (int i = 0; i < capacity; i++) {
        table[i] = nullptr;
    }
}

StudentHashTable::~StudentHashTable() {
    for (int i = 0; i < capacity; i++) {
        StudentHashNode* entry = table[i];
        while (entry != nullptr) {
            StudentHashNode* prev = entry;
            entry = entry->next;
            freeStudentData(prev->data);
            delete prev;
        }
    }
    delete[] table;
}

int StudentHashTable::hashKey(int id) const {
    return id % capacity;
}

void StudentHashTable::insert(const Student& s) {
    int index = hashKey(s.id);
    StudentHashNode* current = table[index];

    while (current != nullptr) {
        if (current->data.id == s.id) {
            freeStudentData(current->data);
            current->data.id = s.id;
            current->data.gpa = s.gpa;
            current->data.name = hStrDup(s.name);
            current->data.major = hStrDup(s.major);
            return;
        }
        current = current->next;
    }

    StudentHashNode* newNode = new StudentHashNode();
    newNode->data.id = s.id;
    newNode->data.gpa = s.gpa;
    newNode->data.name = hStrDup(s.name);
    newNode->data.major = hStrDup(s.major);

    newNode->next = table[index];
    table[index] = newNode;
}

bool StudentHashTable::remove(int id) {
    int index = hashKey(id);
    StudentHashNode* current = table[index];
    StudentHashNode* prev = nullptr;

    while (current != nullptr) {
        if (current->data.id == id) {
            if (prev == nullptr) {
                table[index] = current->next;
            }
            else {
                prev->next = current->next;
            }
            freeStudentData(current->data);
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

Student* StudentHashTable::find(int id) {
    int index = hashKey(id);
    StudentHashNode* current = table[index];
    while (current != nullptr) {
        if (current->data.id == id) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}