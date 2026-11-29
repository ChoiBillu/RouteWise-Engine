#ifndef ROUTEWISE_LINEAR_H
#define ROUTEWISE_LINEAR_H
#include "records.h"
using namespace std;

template <class Value>
class Queue  {
private:                                  
    struct Node {
        Value value;
        Node* next;
    };                                                                                 
    Node* frontNode;
    Node* rearNode;
    int count;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
public:
    Queue() {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }
    ~Queue() {
        clear();
    }
    void enqueue(const Value& value) {
        Node* node = new Node;
        node->value = value;
        node->next = nullptr;
        if (rearNode == nullptr) {
            frontNode = node;
        }
        else {
            rearNode->next = node;
        }
        rearNode = node;
        count++;
    }
    bool dequeue(Value& value) {
        if (frontNode == nullptr) {
            return false;
        }
        Node* node = frontNode;
        value = node->value;
        frontNode = node->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete node;
        count--;
        return true;
    }
    bool peek(Value& value) const {
        if (frontNode == nullptr) {
            return false;
        }
        value = frontNode->value;
        return true;
    }
    int size() const {
        return count;
    }
    void clear() {
        while (frontNode != nullptr) {
            Node* node = frontNode;
            frontNode = node->next;
            delete node;
        }
        rearNode = nullptr;
        count = 0;
    }
    void copyTo(Value* values) const {
        Node* node = frontNode;
        int index = 0;
        while (node != nullptr) {
            values[index++] = node->value;
            node = node->next;
        }
    }
    void restore(const Value* values, int length) {
        clear();
        for (int i = 0; i < length; i++) {
            enqueue(values[i]);
        }
    }
};

template <class Value>
class Stack {
private:
    struct Node {
        Value value;
        Node* next;
    };
    Node* topNode;
    int count;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
public:
    Stack() {
        topNode = nullptr;
        count = 0;
    }
    ~Stack() {
        while (topNode != nullptr) {
            Node* node = topNode;
            topNode = node->next;
            delete node;
        }
    }
    void push(const Value& value) {
        Node* node = new Node;
        node->value = value;
        node->next = topNode;
        topNode = node;
        count++;
    }
    bool pop(Value& value) {
        if (topNode == nullptr) {
            return false;
        }
        Node* node = topNode;
        value = node->value;
        topNode = node->next;
        delete node;
        count--;
        return true;
    }
    int size() const {
        return count;
    }
    void copyTo(Value* values) const {
        Node* node = topNode;
        int index = 0;
        while (node != nullptr) {
            values[index++] = node->value;
            node = node->next;
        }
    }
};

struct DeliveryRequest {
    Parcel* parcel;
    int priority;
    long long arrivalSequence;
};

class DeliveryHeap {
private:
    DeliveryRequest* items;
    int count;
    int capacity;
    bool higher(const DeliveryRequest& first, const DeliveryRequest& second) const;
    void grow();
    void swapItems(int first, int second);
    DeliveryHeap(const DeliveryHeap&) = delete;
    DeliveryHeap& operator=(const DeliveryHeap&) = delete;
public:
    DeliveryHeap();
    ~DeliveryHeap();
    void push(const DeliveryRequest& request);
    bool pop(DeliveryRequest& request);
    bool peek(DeliveryRequest& request) const;
    int size() const;
    void copyTo(DeliveryRequest* values) const;
    void restore(const DeliveryRequest* values, int length);
};

class HistoryList {
private:
    struct Node {
        int trackingId;
        string status;
        Node* previous;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;
    HistoryList(const HistoryList&) = delete;
    HistoryList& operator=(const HistoryList&) = delete;
public:
    HistoryList();
    ~HistoryList();
    void append(int trackingId, const string& status);
    void removeLast();
    void restore(int length);
    int size() const;
    void display() const;
    void writeRecords(ostream& output) const;
};

struct Snapshot {
    Parcel* parcel;
    string previousStatus;
    int previousPriority;
    long long nextSequence;
    int normalCount;
    int urgentCount;
    int historyCount;
    DeliveryRequest* normalItems;
    DeliveryRequest* urgentItems;
    Snapshot();
    ~Snapshot();
private:
    Snapshot(const Snapshot&) = delete;
    Snapshot& operator=(const Snapshot&) = delete;
};


#endif
