#include "LinkedList.h"

// ==========================================
// ÏæÇá ãÓÇÚÏÉ íÏæíÉ (Private Helper Functions)
// ==========================================

// ÍÓÇÈ Øæá ÇáäÕ íÏæíÇð
int listStrLen(const char* str) {
    if (str == nullptr) return 0;
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// äÓÎ ÇáäÕ íÏæíÇð
void listStrCopy(char* dest, const char* src) {
    if (src == nullptr) {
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

// ÅäÔÇÁ äÓÎÉ ÌÏíÏÉ ãä ÇáäÕ Ýí ÇáÐÇßÑÉ (Deep Copy Helper)
char* listStrDup(const char* src) {
    if (src == nullptr) return nullptr;
    int len = listStrLen(src);
    char* newStr = new char[len + 1];
    listStrCopy(newStr, src);
    return newStr;
}

// ==========================================
// ÊäÝíÐ StudentNode (ÇáÚÞÏÉ)
// ==========================================

// ÇáÈäÇÁ: äÞæã ÈäÓÎ ÇáÈíÇäÇÊ íÏæíÇð áÖãÇä ÇÓÊÞáÇáíÉ ÇáÚÞÏÉ
StudentNode::StudentNode(const Student& s) : next(nullptr) {
    // äÓÎ ÇáÃÑÞÇã ãÈÇÔÑÉ
    this->data.id = s.id;
    this->data.gpa = s.gpa;

    // äÓÎ ÇáäÕæÕ íÏæíÇð (Deep Copy)
    // äÝÊÑÖ Ãä Student íÍÊæí Úáì char* name æ char* major
    this->data.name = listStrDup(s.name);
    this->data.major = listStrDup(s.major);
}

// ÇáåÏã: ÊäÙíÝ ÇáÐÇßÑÉ ÇáãÍÌæÒÉ ááäÕæÕ ÏÇÎá åÐå ÇáÚÞÏÉ
StudentNode::~StudentNode() {
    if (data.name != nullptr) {
        delete[] data.name;
        data.name = nullptr;
    }
    if (data.major != nullptr) {
        delete[] data.major;
        data.major = nullptr;
    }
}

// ==========================================
// ÊäÝíÐ StudentLinkedList (ÇáÞÇÆãÉ)
// ==========================================

StudentLinkedList::StudentLinkedList()
    : head(nullptr) {
}

// ÚäÏ ÍÐÝ ÇáÞÇÆãÉ¡ íÌÈ ÇáãÑæÑ Úáì ßá ÇáÚÞÏ æÍÐÝåÇ
StudentLinkedList::~StudentLinkedList() {
    StudentNode* cur = head;
    while (cur != nullptr) {
        StudentNode* nxt = cur->next;
        // ÇÓÊÏÚÇÁ delete Úáì ÇáÚÞÏÉ ÓíÞæã ÈÊÔÛíá ~StudentNode
        // æÇáÐí ÈÏæÑå ÓíÍÐÝ äÕæÕ ÇáÇÓã æÇáÊÎÕÕ
        delete cur;
        cur = nxt;
    }
    head = nullptr;
}

void StudentLinkedList::addFront(const Student& s) {
    // ÅäÔÇÁ ÚÞÏÉ ÌÏíÏÉ (ÓíÊã äÓÎ ÇáÈíÇäÇÊ ÏÇÎá ÇáÈäÇÁ)
    StudentNode* node = new StudentNode(s);

    // ÑÈØ ÇáÚÞÏÉ ÇáÌÏíÏÉ ÈÑÃÓ ÇáÞÇÆãÉ ÇáÍÇáí
    node->next = head;

    // ÊÍÏíË ÇáÑÃÓ áíÔíÑ ááÚÞÏÉ ÇáÌÏíÏÉ
    head = node;
}

bool StudentLinkedList::removeById(int id) {
    StudentNode* cur = head;
    StudentNode* prev = nullptr;

    while (cur != nullptr) {
        if (cur->data.id == id) {
            // æÌÏäÇ ÇáÚäÕÑ
            if (prev != nullptr) {
                // ÇáÚäÕÑ Ýí ÇáæÓØ Ãæ ÇáäåÇíÉ: äÊÎØÇå
                prev->next = cur->next;
            }
            else {
                // ÇáÚäÕÑ åæ ÇáÑÃÓ: äÍÑß ÇáÑÃÓ
                head = cur->next;
            }

            // ÍÐÝ ÇáÚÞÏÉ (ÓíäÙÝ ÇáÐÇßÑÉ ÊáÞÇÆíÇð ÚÈÑ ÇáãÏãÑ)
            delete cur;
            return true;
        }
        // ÇáÇäÊÞÇá ááÚÞÏÉ ÇáÊÇáíÉ
        prev = cur;
        cur = cur->next;
    }
    return false; // áã íÊã ÇáÚËæÑ Úáíå
}

Student* StudentLinkedList::findById(int id) {
    StudentNode* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return &cur->data; // ÅÑÌÇÚ ãÄÔÑ ááÈíÇäÇÊ ÏÇÎá ÇáÞÇÆãÉ
        }
        cur = cur->next;
    }
    return nullptr;
}