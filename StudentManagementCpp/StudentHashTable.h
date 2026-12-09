#pragma once
#include "Student.h"


struct StudentHashNode {
    Student data;
    StudentHashNode* next;
};

class StudentHashTable {
private:
    StudentHashNode** table;
    int capacity;

    int hashKey(int id) const;

public:
    StudentHashTable(int cap = 101);
    ~StudentHashTable();

    void insert(const Student& s);
    bool remove(int id);
    Student* find(int id);
};