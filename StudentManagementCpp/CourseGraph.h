#pragma once
#include <string>

using namespace std;

struct PrereqNode {
    string courseCode;
    PrereqNode* next;
    PrereqNode(string c) : courseCode(c), next(nullptr) {}
};

// تم تغيير الاسم لمنع التضارب
struct CourseHashNode {
    string key;
    PrereqNode* prereqsHead;
    CourseHashNode* next;

    CourseHashNode(string k) : key(k), prereqsHead(nullptr), next(nullptr) {}
};

class CourseGraph {
private:
    static const int TABLE_SIZE = 101;
    CourseHashNode* table[TABLE_SIZE]; // تحديث الاسم هنا

    int hashFunction(const string& key) const;

public:
    CourseGraph();
    ~CourseGraph();

    void addPrerequisite(const string& course, const string& prereq);
    PrereqNode* getPrerequisites(const string& course) const;
};