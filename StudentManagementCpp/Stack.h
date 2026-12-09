#pragma once

class OperationStack {
private:
    char** items;
    int top;
    int capacity;

public:
    OperationStack();
    ~OperationStack();

    void push(const char* op);
    bool pop(char*& out);
    bool empty() const;

    // دالة جديدة: استرجاع كل العناصر كـ مصفوفة
    char** toArray(int& outCount) const;
};