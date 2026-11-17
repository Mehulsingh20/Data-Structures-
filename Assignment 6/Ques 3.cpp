#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(nullptr) {}
};

int sizeDoubly(DNode* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

int sizeCircular(CNode* head) {
    if (!head) return 0;
    int count = 0;
    CNode* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

int main() {
    DNode* dHead = new DNode(10);
    dHead->next = new DNode(20);
    dHead->next->prev = dHead;
    dHead->next->next = new DNode(30);
    dHead->next->next->prev = dHead->next;

    CNode* cHead = new CNode(1);
    cHead->next = new CNode(2);
    cHead->next->next = new CNode(3);
    cHead->next->next->next = new CNode(4);
    cHead->next->next->next->next = cHead;

    cout << "Size of Doubly Linked List: " << sizeDoubly(dHead) << endl;
    cout << "Size of Circular Linked List: " << sizeCircular(cHead) << endl;
    return 0;
}