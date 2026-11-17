#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int val) {
    if (!root) return new Node(val);
    if (val < root->data) root->left = insert(root->left, val);
    else if (val > root->data) root->right = insert(root->right, val);
    return root;
}

Node* searchRecursive(Node* root, int key) {
    if (!root || root->data == key) return root;
    if (key < root->data) return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}

Node* searchIterative(Node* root, int key) {
    while (root && root->data != key) {
        if (key < root->data) root = root->left;
        else root = root->right;
    }
    return root;
}

Node* findMax(Node* root) {
    if (!root) return nullptr;
    while (root->right) root = root->right;
    return root;
}

Node* findMin(Node* root) {
    if (!root) return nullptr;
    while (root->left) root = root->left;
    return root;
}

Node* inorderSuccessor(Node* root, Node* target) {
    if (!target) return nullptr;
    if (target->right) return findMin(target->right);

    Node* succ = nullptr;
    while (root) {
        if (target->data < root->data) {
            succ = root;
            root = root->left;
        } else if (target->data > root->data) {
            root = root->right;
        } else {
            break;
        }
    }
    return succ;
}

Node* inorderPredecessor(Node* root, Node* target) {
    if (!target) return nullptr;
    if (target->left) return findMax(target->left);

    Node* pred = nullptr;
    while (root) {
        if (target->data > root->data) {
            pred = root;
            root = root->right;
        } else if (target->data < root->data) {
            root = root->left;
        } else {
            break;
        }
    }
    return pred;
}

int main() {
    Node* root = nullptr;
    int arr[] = {20, 10, 30, 5, 15, 25, 35};
    for (int x : arr) root = insert(root, x);

    Node* foundRec = searchRecursive(root, 15);
    Node* foundIter = searchIterative(root, 25);
    cout << "Recursive Search (15): " << (foundRec ? "Found" : "Not Found") << endl;
    cout << "Iterative Search (25): " << (foundIter ? "Found" : "Not Found") << endl;

    cout << "Minimum: " << findMin(root)->data << endl;
    cout << "Maximum: " << findMax(root)->data << endl;

    Node* target = searchIterative(root, 15);
    Node* succ = inorderSuccessor(root, target);
    Node* pred = inorderPredecessor(root, target);

    cout << "In-order Successor of 15:   " << (succ ? to_string(succ->data) : "None") << endl;
    cout << "In-order Predecessor of 15: " << (pred ? to_string(pred->data) : "None") << endl;

    return 0;
}