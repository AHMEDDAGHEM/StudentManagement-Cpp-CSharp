#include "CourseGraph.h"

int CourseGraph::hashFunction(const string& key) const {
    unsigned long hash = 5381;
    for (char c : key) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}

CourseGraph::CourseGraph() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

CourseGraph::~CourseGraph() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        CourseHashNode* current = table[i];
        while (current != nullptr) {
            PrereqNode* p = current->prereqsHead;
            while (p != nullptr) {
                PrereqNode* tempP = p;
                p = p->next;
                delete tempP;
            }
            CourseHashNode* tempH = current;
            current = current->next;
            delete tempH;
        }
    }
}

void CourseGraph::addPrerequisite(const string& course, const string& prereq) {
    int index = hashFunction(course);
    CourseHashNode* current = table[index];
    while (current != nullptr) {
        if (current->key == course) {
            break;
        }
        current = current->next;
    }

    if (current == nullptr) {
        CourseHashNode* newNode = new CourseHashNode(course);
        newNode->next = table[index];
        table[index] = newNode;
        current = newNode;
    }

    PrereqNode* newPrereq = new PrereqNode(prereq);
    newPrereq->next = current->prereqsHead;
    current->prereqsHead = newPrereq;
}

PrereqNode* CourseGraph::getPrerequisites(const string& course) const {
    int index = hashFunction(course);
    CourseHashNode* current = table[index];

    while (current != nullptr) {
        if (current->key == course) {
            return current->prereqsHead;
        }
        current = current->next;
    }
    return nullptr;
}