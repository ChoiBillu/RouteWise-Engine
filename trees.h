#ifndef ROUTEWISE_TREES_H
#define ROUTEWISE_TREES_H

#include "records.h"
using namespace std;

class Bst {
private:
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
    };
    Node* root;
    int count;
    Node* insertNode(Node* node, Parcel* parcel);
    int nodeHeight(Node* node) const;
    void traverse(Node* node) const;
    void destroy(Node* node);
    Bst(const Bst&) = delete;
    Bst& operator=(const Bst&) = delete;
public:
    Bst();
    ~Bst();
    void insert(Parcel* parcel);
    Parcel* search(int trackingId, int& comparisons) const;
    void inOrder() const;
    int height() const;
    int size() const;
};

class Avl {
private:
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
        int height;
    };
    Node* root;
    int count;
    int nodeHeight(Node* node) const;
    int balance(Node* node) const;
    void updateHeight(Node* node);
    Node* rotateRight(Node* node);
    Node* rotateLeft(Node* node);
    Node* insertNode(Node* node, Parcel* parcel);
    void traverse(Node* node) const;
    void destroy(Node* node);
    Avl(const Avl&) = delete;
    Avl& operator=(const Avl&) = delete;
public:
    Avl();
    ~Avl();
    void insert(Parcel* parcel);
    Parcel* search(int trackingId, int& comparisons) const;
    void inOrder() const;
    int height() const;
    int size() const;
};

#endif
