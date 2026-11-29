#include "trees.h"
using namespace std;

Bst::Bst() {
    root = nullptr;
    count = 0;
}

Bst::~Bst() {
    destroy(root);
}

void Bst::destroy(Node* node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

Bst::Node* Bst::insertNode(Node* node, Parcel* parcel) {
    if (node == nullptr) {
        Node* next = new Node;
        next->parcel = parcel;
        next->left = nullptr;
        next->right = nullptr;
        count++;
        return next;
    }
    if (parcel->trackingId < node->parcel->trackingId) {
        node->left = insertNode(node->left, parcel);
    }
    else if (parcel->trackingId > node->parcel->trackingId) {
        node->right = insertNode(node->right, parcel);
    }
    return node;
}

void Bst::insert(Parcel* parcel)
{
    if (parcel == nullptr)
    {
        return;
    }
    root = insertNode(root, parcel);
}

Parcel* Bst::search(int trackingId, int& comparisons) const {
    comparisons = 0;
    Node* node = root;
    while (node != nullptr) {
        comparisons++;
        if (trackingId == node->parcel->trackingId) {
            return node->parcel;
        }
        if (trackingId < node->parcel->trackingId) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    return nullptr;
}

int Bst::nodeHeight(Node* node) const {
    if (node == nullptr) {
        return 0;
    }
    int left = nodeHeight(node->left);
    int right = nodeHeight(node->right);
    return 1 + (left > right ? left : right);
}

// Displays the parcels in ascending order of their tracking IDs
void Bst::traverse(Node* node) const {
    if (node != nullptr) {
        traverse(node->left);
        displayParcel(node->parcel);
        traverse(node->right);
    }
}

void Bst::inOrder() const {
    traverse(root);
}

int Bst::height() const {
    return nodeHeight(root);
}

int Bst::size() const {
    return count;
}

Avl::Avl() {
    root = nullptr;
    count = 0;
}

Avl::~Avl() {
    destroy(root);
}

void Avl::destroy(Node* node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

int Avl::nodeHeight(Node* node) const {
    return node == nullptr ? 0 : node->height;
}

int Avl::balance(Node* node) const {
    if (node == nullptr) {
        return 0;
    }
    return nodeHeight(node->left) - nodeHeight(node->right);
}

void Avl::updateHeight(Node* node) {
    int left = nodeHeight(node->left);
    int right = nodeHeight(node->right);
    node->height = 1 + (left > right ? left : right);
}

Avl::Node* Avl::rotateRight(Node* node) {
    Node* next = node->left;
    node->left = next->right;
    next->right = node;
    updateHeight(node);
    updateHeight(next);
    return next;
}

Avl::Node* Avl::rotateLeft(Node* node) {
    Node* next = node->right;
    node->right = next->left;
    next->left = node;
    updateHeight(node);
    updateHeight(next);
    return next;
}

Avl::Node* Avl::insertNode(Node* node, Parcel* parcel) {
    if (node == nullptr) {
        Node* next = new Node;
        next->parcel = parcel;
        next->left = nullptr;
        next->right = nullptr;
        next->height = 1;
        count++;
        return next;
    }
    if (parcel->trackingId < node->parcel->trackingId) {
        node->left = insertNode(node->left, parcel);
    }
    else if (parcel->trackingId > node->parcel->trackingId) {
        node->right = insertNode(node->right, parcel);
    }
    else {
        return node;
    }
    updateHeight(node);
    int factor = balance(node);
    if (factor > 1) {
        if (balance(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }
    if (factor < -1) {
        if (balance(node->right) > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }
    return node;
}

void Avl::insert(Parcel* parcel) 
{
    if (parcel == nullptr)
    {
        return;
    }
    root = insertNode(root, parcel);
}

Parcel* Avl::search(int trackingId, int& comparisons) const {
    comparisons = 0;
    Node* node = root;
    while (node != nullptr) {
        comparisons++;
        if (trackingId == node->parcel->trackingId) {
            return node->parcel;
        }
        if (trackingId < node->parcel->trackingId) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    return nullptr;
}

// Displays the parcels in ascending order of their tracking IDs
void Avl::traverse(Node* node) const {
    if (node != nullptr) {
        traverse(node->left);
        displayParcel(node->parcel);
        traverse(node->right);
    }
}

void Avl::inOrder() const {
    traverse(root);
}

int Avl::height() const {
    return nodeHeight(root);
}

int Avl::size() const {
    return count;
}
