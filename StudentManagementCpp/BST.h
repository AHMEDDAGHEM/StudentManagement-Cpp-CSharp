#pragma once
#include "Student.h"
#include <iostream> 

using namespace std;

struct StudentBSTNode {
    Student data;
    StudentBSTNode* left;
    StudentBSTNode* right;

    StudentBSTNode(const Student& s);
};

class StudentBST {
private:
    StudentBSTNode* root;

public:
    StudentBST();
    ~StudentBST();

    void insert(const Student& s);
    Student* search(int id);
    void remove(int id);
};