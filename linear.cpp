#include "linear.h"
using namespace std;

DeliveryHeap::DeliveryHeap() {
    capacity = 4;
    count = 0;
    items = new DeliveryRequest[capacity];
}

DeliveryHeap::~DeliveryHeap() {
    delete[] items;
}

bool DeliveryHeap::higher(const DeliveryRequest& first, const DeliveryRequest& second) const {
    if (first.priority != second.priority) {
        return first.priority > second.priority;
    }
    return first.arrivalSequence < second.arrivalSequence;
}

void DeliveryHeap::grow() {
    capacity *= 2;
    DeliveryRequest* next = new DeliveryRequest[capacity];
    for (int i = 0; i < count; i++) {
        next[i] = items[i];
    }
    delete[] items;
    items = next;
}

void DeliveryHeap::swapItems(int first, int second) {
    DeliveryRequest temp = items[first];
    items[first] = items[second];
    items[second] = temp;
}

void DeliveryHeap::push(const DeliveryRequest& request) {
    if (count == capacity) {
        grow();
    }
    int index = count++;
    items[index] = request;
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!higher(items[index], items[parent])) {
            break;
        }
        swapItems(index, parent);
        index = parent;
    }
}

bool DeliveryHeap::pop(DeliveryRequest& request) {
    if (count == 0) {
        return false;
    }
    request = items[0];
    count--;
    if (count == 0) {
        return true;
    }
    items[0] = items[count];
    int index = 0;
    while (index < count / 2) {
        int left = 2 * index + 1;
        int right = left + 1;
        int best = left;
        if (right < count && higher(items[right], items[left])) {
            best = right;
        }
        if (!higher(items[best], items[index])) {
            break;
        }
        swapItems(index, best);
        index = best;
    }
    return true;
}

bool DeliveryHeap::peek(DeliveryRequest& request) const {
    if (count == 0) {
        return false;
    }
    request = items[0];
    return true;
}

int DeliveryHeap::size() const {
    return count;
}

void DeliveryHeap::copyTo(DeliveryRequest* values) const {
    for (int i = 0; i < count; i++) {
        values[i] = items[i];
    }
}

void DeliveryHeap::restore(const DeliveryRequest* values, int length) {
    while (capacity < length) {
        grow();
    }
    count = length;
    for (int i = 0; i < count; i++) {
        items[i] = values[i];
    }
}

HistoryList::HistoryList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

HistoryList::~HistoryList() {
    restore(0);
}

void HistoryList::append(int trackingId, const string& status) {
    Node* node = new Node;
    node->trackingId = trackingId;
    node->status = status;
    node->previous = tail;
    node->next = nullptr;
    if (tail == nullptr) {
        head = node;
    }
    else {
        tail->next = node;
    }
    tail = node;
    count++;
}

void HistoryList::removeLast() {
    if (tail == nullptr) {
        return;
    }
    Node* node = tail;
    tail = node->previous;
    if (tail == nullptr) {
        head = nullptr;
    }
    else {
        tail->next = nullptr;
    }
    delete node;
    count--;
}

void HistoryList::restore(int length) {
    while (count > length) {
        removeLast();
    }
}

int HistoryList::size() const {
    return count;
}

void HistoryList::display() const {
    cout << endl << "Delivery History" << endl;
    if (head == nullptr) {
        cout << "No delivery history." << endl;
        return;
    }
    cout << "Tracking ID\tStatus" << endl;
    Node* node = head;
    while (node != nullptr) {
        cout << node->trackingId << "\t\t" << node->status << endl;
        node = node->next;
    }
}

void HistoryList::writeRecords(ostream& output) const {
    Node* node = head;
    while (node != nullptr) {
        output << node->trackingId << endl << node->status << endl;
        node = node->next;
    }
}

Snapshot::Snapshot() {
    parcel = nullptr;
    previousPriority = 0;
    nextSequence = 0;
    normalCount = 0;
    urgentCount = 0;
    historyCount = 0;
    normalItems = nullptr;
    urgentItems = nullptr;
}

Snapshot::~Snapshot() {
    delete[] normalItems;
    delete[] urgentItems;
}
