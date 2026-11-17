#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

bool isBSTUtil(Node* root, long long minVal, long long maxVal) {
    if (!root) return true;
    if (root->data <= minVal || root->data >= maxVal) return false;
    return isBSTUtil(root->left, minVal, root->data) &&
           isBSTUtil(root->right, root->data, maxVal);
}

bool isBST(Node* root) {
    return isBSTUtil(root, LLONG_MIN, LLONG_MAX);
}

int main() {
    Node* validBST = new Node(10);
    validBST->left = new Node(5);
    validBST->right = new Node(15);
    validBST->left->left = new Node(2);
    validBST->left->right = new Node(7);

    Node* invalidBST = new Node(10);
    invalidBST->left = new Node(5);
    invalidBST->right = new Node(15);
    invalidBST->left->right = new Node(12);

    cout << "Tree 1 is BST: " << (isBST(validBST) ? "Yes" : "No") << endl;
    cout << "Tree 2 is BST: " << (isBST(invalidBST) ? "Yes" : "No") << endl;

    return 0;
}