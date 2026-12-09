#pragma once

// ÅÒÇáÉ ÇáãßÊÈÇÊ ÇáŞíÇÓíÉ ÇáãÚÊãÏÉ Úáì ÇáĞÇßÑÉ ÇáÃæÊæãÇÊíßíÉ
// #include <queue>
// #include <string>
// #include <vector>

// åíßá ÇáÈíÇäÇÊ ÇáãÎÒäÉ
struct QueueEntry {
    int id;
    char* reason; // äÕ ÏíäÇãíßí ÈÏáÇğ ãä string
};

// ÚŞÏÉ ÇáØÇÈæÑ (Linked List Node)
struct QueueNode {
    QueueEntry data;
    QueueNode* next;
};

class StudentQueue {
private:
    QueueNode* frontNode; // ãÄÔÑ áÃæá ÚäÕÑ (ááÎÑæÌ)
    QueueNode* rearNode;  // ãÄÔÑ áÂÎÑ ÚäÕÑ (ááÅÖÇİÉ)
    int count;            // ÊÊÈÚ ÚÏÏ ÇáÚäÇÕÑ

public:
    StudentQueue();
    ~StudentQueue();

    // ÅÖÇİÉ ØÇáÈ ááØÇÈæÑ (íÊã äÓÎ ÓÈÈ ÇáÅÖÇİÉ)
    void enqueue(int id, const char* reason);

    // ÓÍÈ ØÇáÈ ãä ÇáØÇÈæÑ
    // ãáÇÍÙÉ: ÇáÜ reason ÇáãÑÊÌÚ İí out íÌÈ ÍĞİå íÏæíÇğ ãä ŞÈá ÇáãÓÊÏÚí
    bool dequeue(QueueEntry& out);

    // ãÚÇíäÉ Ãæá ÚäÕÑ Ïæä ÍĞİå
    bool peek(QueueEntry& out) const;

    // åá ÇáØÇÈæÑ İÇÑÛ¿
    bool empty() const;

    // ÃÎĞ áŞØÉ ááØÇÈæÑ ÈÇáßÇãá
    // íÑÌÚ ãÕİæİÉ ÏíäÇãíßíÉ¡ æíÖÚ ÍÌãåÇ İí outCount
    QueueEntry* snapshot(int& outCount) const;
};