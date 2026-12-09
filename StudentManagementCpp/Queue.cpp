#include "Queue.h"
#include <iostream>

using namespace std; // ·«” Œœ«„ NULL √Ê nullptr Ê«·ÿ»«⁄… ≈‰ ·“„

// ==========================================
// œÊ«· „”«⁄œ… ÌœÊÌ… ··‰’Ê’ (Private Helpers)
// ==========================================

// Õ”«» «·ÿÊ·
int qStrLen(const char* str) {
    if (!str) return 0;
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

// ‰”Œ «·‰’
void qStrCopy(char* dest, const char* src) {
    if (!src) {
        dest[0] = '\0';
        return;
    }
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// ≈‰‘«¡ ‰”Œ… ÃœÌœ… (Allocating new memory)
char* qStrDup(const char* src) {
    if (!src) return nullptr;
    int len = qStrLen(src);
    char* newStr = new char[len + 1];
    qStrCopy(newStr, src);
    return newStr;
}

// ==========================================
//  ‰›Ì– StudentQueue
// ==========================================

StudentQueue::StudentQueue() {
    frontNode = nullptr;
    rearNode = nullptr;
    count = 0;
}

// «·„œ„—:  ‰ŸÌ› ﬂ· «·⁄ﬁœ Ê„« »œ«Œ·Â« „‰ ‰’Ê’
StudentQueue::~StudentQueue() {
    QueueNode* current = frontNode;
    while (current != nullptr) {
        QueueNode* next = current->next;

        // Õ–› «·‰’ «·„ÕÃÊ“ œ«Œ· «·⁄ﬁœ…
        if (current->data.reason != nullptr) {
            delete[] current->data.reason;
        }

        delete current; // Õ–› «·⁄ﬁœ… ‰›”Â«
        current = next;
    }
}

void StudentQueue::enqueue(int id, const char* reason) {
    // ≈‰‘«¡ ⁄ﬁœ… ÃœÌœ…
    QueueNode* newNode = new QueueNode();
    newNode->data.id = id;

    // ‰”Œ «·‰’ ÌœÊÌ« (Deep Copy)
    newNode->data.reason = qStrDup(reason);
    newNode->next = nullptr;

    // —»ÿ «·⁄ﬁœ… »«·ÿ«»Ê—
    if (rearNode == nullptr) {
        // «·ÿ«»Ê— ›«—€° «·⁄ﬁœ… ÂÌ «·√Ê·Ï Ê«·√ŒÌ—…
        frontNode = newNode;
        rearNode = newNode;
    }
    else {
        // «·≈÷«›… ›Ì «·‰Â«Ì…
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
}

bool StudentQueue::dequeue(QueueEntry& out) {
    if (frontNode == nullptr) {
        return false;
    }

    QueueNode* temp = frontNode;

    // ‰ﬁ· «·»Ì«‰«  ··„” œ⁄Ì
    out.id = temp->data.id;
    // ‰ﬁ· „·ﬂÌ… „ƒ‘— «·‰’ (Pointer Ownership Transfer)
    // ·« ‰‰”Œ «·‰’ Â‰«° »· ‰⁄ÿÌ «·„ƒ‘— ··„” œ⁄Ì ·Ì’»Õ „”ƒÊ·« ⁄‰Â
    out.reason = temp->data.reason;

    //  Õ—Ìﬂ «·—√”
    frontNode = frontNode->next;

    // ≈–« √’»Õ «·ÿ«»Ê— ›«—€«° ‰ÕœÀ «·„ƒ‘— «·Œ·›Ì √Ì÷«
    if (frontNode == nullptr) {
        rearNode = nullptr;
    }

    // Õ–› «·⁄ﬁœ… («·ÂÌﬂ· ›ﬁÿ)° «·»Ì«‰«  «·‰’Ì… «‰ ﬁ·  ·‹ out
    // ·–« ·« ‰Õ–› temp->data.reason Â‰«
    delete temp;

    count--;
    return true;
}

bool StudentQueue::peek(QueueEntry& out) const {
    if (frontNode == nullptr) {
        return false;
    }

    out.id = frontNode->data.id;
    // Â‰« ÌÃ» ‰”Œ «·‰’ ·√‰ Peek ·«  Õ–› «·⁄‰’—° Ê«·–«ﬂ—… ·«  “«· „„·Êﬂ… ··ÿ«»Ê—
    // «·„” œ⁄Ì ”ÌÕ’· ⁄·Ï ‰”Œ… Œ«’… »Â
    out.reason = qStrDup(frontNode->data.reason);

    return true;
}

bool StudentQueue::empty() const {
    return frontNode == nullptr;
}

// œ«·… snapshot  ” »œ· vector<QueueEntry>
//  —Ã⁄ „’›Ê›… Ê„ƒ‘— ·⁄œœ «·⁄‰«’— ⁄»— outCount
QueueEntry* StudentQueue::snapshot(int& outCount) const {
    outCount = count;
    if (count == 0) return nullptr;

    // ÕÃ“ „’›Ê›… œÌ‰«„ÌﬂÌ…
    QueueEntry* arr = new QueueEntry[count];

    QueueNode* current = frontNode;
    int index = 0;
    while (current != nullptr) {
        arr[index].id = current->data.id;
        // ‰”Œ ⁄„Ìﬁ ··‰’ ·ﬂ· ⁄‰’— ›Ì «··ﬁÿ…
        arr[index].reason = qStrDup(current->data.reason);

        current = current->next;
        index++;
    }

    return arr;
}