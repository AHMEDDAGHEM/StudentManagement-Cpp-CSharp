#pragma once

#include "Student.h"
#include "LinkedList.h"
#include "BST.h"
#include "StudentHashTable.h"
#include "Queue.h"
#include "Stack.h"
#include "CourseGraph.h"
#include "Sort.h"
#include "Search.h"

// åíßá áÚãáíÇÊ ÇáÊÑÇÌÚ (Undo)
enum class ActionType {
    Add,
    Delete
};

struct UndoRecord {
    ActionType type;
    Student data;
};

// ÊÚÑíİ ãßÏÓ ÎÇÕ áÚãáíÇÊ Undo (ÈÏáÇğ ãä std::stack)
class UndoStack {
private:
    struct UndoNode {
        UndoRecord record;
        UndoNode* next;
    };
    UndoNode* topNode;

public:
    UndoStack() : topNode(nullptr) {}
    ~UndoStack();

    void push(const UndoRecord& rec);
    bool pop(UndoRecord& out);
    bool empty() const;
};

class StudentManager {
private:
    StudentLinkedList studentList;   // ÇáãÕÏÑ ÇáÃÓÇÓí
    StudentBST        studentTree;   // ÔÌÑÉ
    StudentHashTable  hashTable;     // ÌÏæá ÊÌÒÆÉ
    StudentQueue      waitQueue;     // ØÇÈæÑ ÇáÇäÊÙÇÑ
    OperationStack    history;       // ÓÌá ÇáÚãáíÇÊ
    CourseGraph       courseGraph;   // ÌÑÇİ ÇáãæÇÏ

    UndoStack         undoStack;     // ãßÏÓ ÇáÊÑÇÌÚ

    // ÏæÇá ãÓÇÚÏÉ áÊÍæíá ÇáŞÇÆãÉ Åáì ãÕİæİÉ (áÛÑÖ ÇáİÑÒ æÇáÈÍË)
    Student* listToArray(int& outCount);

public:
    StudentManager();
    ~StudentManager();

    // CRUD
    bool addStudent(const Student& s);

    // ÊÍÏíË íÓÊŞÈá char* ÈÏáÇğ ãä string
    bool updateStudent(int id, const char* name, const char* major, double gpa);

    bool deleteStudent(int id);

    // ÇáÊÑÇÌÚ
    bool undoLastOperation();

    // ÇáÈÍË ÇáÓÑíÚ ÚÈÑ ÇáåÇÔ
    Student* findStudent(int id);

    // ÇÓÊÑÌÇÚ ÌãíÚ ÇáØáÇÈ ßãÕİæİÉ
    // íÚíÏ ãÄÔÑ ááãÕİæİÉ æíÖÚ ÇáÚÏÏ İí outCount
    Student* getAllStudents(int& outCount);

    // ÇáÈÍË (íÚíÏ ÇáİåÑÓ)
    int searchByIdSequential(int id);
    int searchByIdBinary(int id);

    // ÇáİÑÒ (íÚíÏ ãÕİæİÉ ÌÏíÏÉ ãÑÊÈÉ)
    Student* sortByIdSelection(int& outCount);
    Student* sortByGpaQuick(int& outCount);

    // ÇáØÇÈæÑ
    void enqueueStudent(int id, const char* reason);
    bool dequeueStudent(QueueEntry& out);
    bool isQueueEmpty() const;

    // áŞØÉ ÇáØÇÈæÑ
    QueueEntry* getQueueSnapshot(int& outCount) const;

    // ÓÌá ÇáÚãáíÇÊ (íÚíÏ ãÕİæİÉ äÕæÕ)
    char** getHistory(int& outCount);

    // ÇáÌÑÇİ
    void addCoursePrerequisite(const char* course, const char* prereq);

    // ÇÓÊÑÌÇÚ ÇáãÊØáÈÇÊ (íÚíÏ ÑÃÓ ÇáŞÇÆãÉ ÇáãÊÕáÉ)
    PrereqNode* getCoursePrerequisites(const char* course) const;
};