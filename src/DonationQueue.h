// ============================================================
// DonationQueue.h — Donation requests as a QUEUE (FIFO)
// DSA used : Queue (linked-list based)
//   Enqueue (new request) ..... O(1)
//   Dequeue (serve request) ... O(1)
//   Peek / display ............ O(1) / O(n)
// Why a queue? Requests must be served FAIRLY — first come,
// first served. A stack (LIFO) would let the newest request
// jump the line, which is unfair to earlier receivers.
// ============================================================
#ifndef DONATION_QUEUE_H
#define DONATION_QUEUE_H

#include "FoodItem.h"
#include <iostream>

struct QNode {
    DonationRequest data;
    QNode* next;
    QNode(const DonationRequest& r) : data(r), next(nullptr) {}
};

class DonationQueue {
private:
    QNode *front, *rear;
    int count;

public:
    DonationQueue() : front(nullptr), rear(nullptr), count(0) {}
    ~DonationQueue() {
        while (front) { QNode* t = front; front = front->next; delete t; }
    }

    bool isEmpty() const { return front == nullptr; }
    int size() const { return count; }

    // Add a request at the rear — O(1)
    void enqueue(const DonationRequest& r) {
        QNode* n = new QNode(r);
        if (!rear) front = rear = n;
        else { rear->next = n; rear = n; }
        count++;
    }

    // Serve the oldest request — O(1). Returns false if empty.
    bool dequeue(DonationRequest& out) {
        if (!front) return false;
        QNode* t = front;
        out = t->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete t; count--;
        return true;
    }

    // Look at the next request without removing it — O(1)
    bool peek(DonationRequest& out) const {
        if (!front) return false;
        out = front->data;
        return true;
    }

    // Display all pending requests, oldest first — O(n)
    void display() const {
        if (!front) { std::cout << "  (no pending requests)\n"; return; }
        std::cout << "  ReqID  Receiver                 FoodID  Qty\n";
        std::cout << "  --------------------------------------------\n";
        for (QNode* p = front; p; p = p->next)
            std::cout << "  " << p->data.requestId << "     " << p->data.receiver
                      << std::string(25 - (int)p->data.receiver.length() > 0 ? 25 - (int)p->data.receiver.length() : 1, ' ')
                      << p->data.foodId << "      " << p->data.quantity << "\n";
    }
};

#endif
