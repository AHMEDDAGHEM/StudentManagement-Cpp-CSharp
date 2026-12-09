#include "Stack.h"
#include <iostream>

// œÊ«· „”«⁄œ…
int stackStrLen(const char* str) {
    int len = 0; while (str[len]) len++; return len;
}
void stackStrCopy(char* dest, const char* src) {
    int i = 0; while (src[i]) { dest[i] = src[i]; i++; } dest[i] = '\0';
}
char* stackStrDup(const char* src) {
    if (!src) return nullptr;
    char* d = new char[stackStrLen(src) + 1];
    stackStrCopy(d, src);
    return d;
}

OperationStack::OperationStack() {
    capacity = 10; top = -1;
    items = new char* [capacity];
}

OperationStack::~OperationStack() {
    if (items) {
        for (int i = 0; i <= top; i++) delete[] items[i];
        delete[] items;
    }
}

void OperationStack::push(const char* op) {
    if (top >= capacity - 1) {
        int newCap = capacity * 2;
        char** newItems = new char* [newCap];
        for (int i = 0; i <= top; i++) newItems[i] = items[i];
        delete[] items;
        items = newItems;
        capacity = newCap;
    }
    top++;
    items[top] = stackStrDup(op);
}

bool OperationStack::pop(char*& out) {
    if (top < 0) return false;
    out = items[top];
    items[top] = nullptr;
    top--;
    return true;
}

bool OperationStack::empty() const { return top == -1; }

//  ‰›Ì– «·œ«·… «·ÃœÌœ… ··”Ã·
char** OperationStack::toArray(int& outCount) const {
    outCount = top + 1;
    if (outCount == 0) return nullptr;

    char** arr = new char* [outCount];
    // ‰‰”Œ „‰ «·√⁄·Ï ··√”›· (LIFO) ·ÌŸÂ— «·√ÕœÀ √Ê·«
    for (int i = 0; i < outCount; i++) {
        arr[i] = stackStrDup(items[top - i]);
    }
    return arr;
}