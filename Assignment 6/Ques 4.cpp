#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* prev;
    Node* next;
    Node(char val) : data(val), prev(nullptr), next(nullptr) {}
};

void insertEnd(Node*& head, char val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

bool isPalindrome(Node* head) {
    if (!head) return true;

    Node* left = head;
    Node* right = head;
    while (right->next) {
        right = right->next;
    }

    while (left != right && left->prev != right) {
        if (left->data != right->data) {
            return false;
        }
        left = left->next;
        right = right->prev;
    }
    return true;
}

int main() {
    Node* head = nullptr;
    string s = "LEVEL";
    for (char c : s) insertEnd(head, c);

    if (isPalindrome(head)) {
        cout << "True (Palindrome)" << endl;
    } else {
        cout << "False (Not a Palindrome)" << endl;
    }
    return 0;
}