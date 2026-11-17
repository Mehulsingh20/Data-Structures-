#include <iostream>
using namespace std;

struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(nullptr) {}
};

class CircularLinkedList {
    CNode* head;

public:
    CircularLinkedList() : head(nullptr) {}

    void insertFirst(int val) {
        CNode* newNode = new CNode(val);
        if (!head) {
            head = newNode;
            newNode->next = head;
            return;
        }
        CNode* temp = head;
        while (temp->next != head) temp = temp->next;
        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }

    void insertLast(int val) {
        CNode* newNode = new CNode(val);
        if (!head) {
            head = newNode;
            newNode->next = head;
            return;
        }
        CNode* temp = head;
        while (temp->next != head) temp = temp->next;
        temp->next = newNode;
        newNode->next = head;
    }

    void insertAfter(int target, int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        CNode* temp = head;
        do {
            if (temp->data == target) {
                CNode* newNode = new CNode(val);
                newNode->next = temp->next;
                temp->next = newNode;
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Node " << target << " not found.\n";
    }

    void insertBefore(int target, int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == target) {
            insertFirst(val);
            return;
        }
        CNode* prev = head;
        CNode* curr = head->next;
        while (curr != head) {
            if (curr->data == target) {
                CNode* newNode = new CNode(val);
                newNode->next = curr;
                prev->next = newNode;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Node " << target << " not found.\n";
    }

    void deleteNode(int target) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == target) {
            if (head->next == head) {
                delete head;
                head = nullptr;
                return;
            }
            CNode* last = head;
            while (last->next != head) last = last->next;
            CNode* temp = head;
            head = head->next;
            last->next = head;
            delete temp;
            return;
        }
        CNode* prev = head;
        CNode* curr = head->next;
        while (curr != head) {
            if (curr->data == target) {
                prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Node " << target << " not found.\n";
    }

    void search(int target) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        CNode* temp = head;
        int pos = 1;
        do {
            if (temp->data == target) {
                cout << "Node " << target << " found at position " << pos << ".\n";
                return;
            }
            temp = temp->next;
            pos++;
        } while (temp != head);
        cout << "Node " << target << " not found.\n";
    }

    void display() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        CNode* temp = head;
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(head)\n";
    }
};

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
    DNode* head;

public:
    DoublyLinkedList() : head(nullptr) {}

    void insertFirst(int val) {
        DNode* newNode = new DNode(val);
        if (!head) {
            head = newNode;
            return;
        }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    void insertLast(int val) {
        DNode* newNode = new DNode(val);
        if (!head) {
            head = newNode;
            return;
        }
        DNode* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }

    void insertAfter(int target, int val) {
        DNode* temp = head;
        while (temp && temp->data != target) temp = temp->next;
        if (!temp) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        DNode* newNode = new DNode(val);
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next) temp->next->prev = newNode;
        temp->next = newNode;
    }

    void insertBefore(int target, int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == target) {
            insertFirst(val);
            return;
        }
        DNode* temp = head;
        while (temp && temp->data != target) temp = temp->next;
        if (!temp) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        DNode* newNode = new DNode(val);
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    void deleteNode(int target) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        DNode* temp = head;
        while (temp && temp->data != target) temp = temp->next;
        if (!temp) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        if (temp == head) head = temp->next;
        if (temp->next) temp->next->prev = temp->prev;
        if (temp->prev) temp->prev->next = temp->next;
        delete temp;
    }

    void search(int target) {
        DNode* temp = head;
        int pos = 1;
        while (temp) {
            if (temp->data == target) {
                cout << "Node " << target << " found at position " << pos << ".\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Node " << target << " not found.\n";
    }

    void display() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        DNode* temp = head;
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    CircularLinkedList cll;
    DoublyLinkedList dll;
    int listType, choice, subChoice, val, target;

    while (true) {
        cout << "\n1. Circular Linked List  2. Doubly Linked List  3. Exit\nSelect List Type: ";
        cin >> listType;
        if (listType == 3) break;
        if (listType != 1 && listType != 2) continue;

        cout << "1. Insert First\n2. Insert Last\n3. Insert Before/After\n4. Delete Specific Node\n5. Search Node\n6. Display\nEnter operation: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) cll.insertFirst(val);
                else dll.insertFirst(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) cll.insertLast(val);
                else dll.insertLast(val);
                break;
            case 3:
                cout << "1. Before  2. After: ";
                cin >> subChoice;
                cout << "Enter target node value: ";
                cin >> target;
                cout << "Enter new value: ";
                cin >> val;
                if (listType == 1) {
                    if (subChoice == 1) cll.insertBefore(target, val);
                    else cll.insertAfter(target, val);
                } else {
                    if (subChoice == 1) dll.insertBefore(target, val);
                    else dll.insertAfter(target, val);
                }
                break;
            case 4:
                cout << "Enter node value to delete: ";
                cin >> target;
                if (listType == 1) cll.deleteNode(target);
                else dll.deleteNode(target);
                break;
            case 5:
                cout << "Enter node value to search: ";
                cin >> target;
                if (listType == 1) cll.search(target);
                else dll.search(target);
                break;
            case 6:
                if (listType == 1) cll.display();
                else dll.display();
                break;
            default:
                cout << "Invalid choice.\n";
        }
    }
    return 0;
}