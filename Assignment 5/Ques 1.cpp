#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class SinglyLinkedList {
    Node* head;

public:
    SinglyLinkedList() : head(nullptr) {}

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void insertBefore(int target, int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == target) {
            insertAtBeginning(val);
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != target) {
            temp = temp->next;
        }
        if (!temp->next) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void insertAfter(int target, int val) {
        Node* temp = head;
        while (temp && temp->data != target) {
            temp = temp->next;
        }
        if (!temp) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteFromBeginning() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    void deleteFromEnd() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (!head->next) {
            delete head;
            head = nullptr;
            return;
        }
        Node* temp = head;
        while (temp->next->next) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
    }

    void deleteSpecific(int target) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == target) {
            deleteFromBeginning();
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != target) {
            temp = temp->next;
        }
        if (!temp->next) {
            cout << "Node " << target << " not found.\n";
            return;
        }
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }

    void search(int target) {
        Node* temp = head;
        int pos = 1;
        while (temp) {
            if (temp->data == target) {
                cout << "Node " << target << " found at position " << pos << " from head.\n";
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
        Node* temp = head;
        while (temp) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    SinglyLinkedList list;
    int choice, subChoice, val, target;

    while (true) {
        cout << "\n--- Singly Linked List Menu ---\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert in between (before/after a node)\n";
        cout << "4. Delete from beginning\n";
        cout << "5. Delete from end\n";
        cout << "6. Delete a specific node\n";
        cout << "7. Search for a node\n";
        cout << "8. Display all nodes\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                list.insertAtBeginning(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                list.insertAtEnd(val);
                break;
            case 3:
                cout << "1. Insert Before  2. Insert After: ";
                cin >> subChoice;
                cout << "Enter target node value: ";
                cin >> target;
                cout << "Enter new value: ";
                cin >> val;
                if (subChoice == 1) list.insertBefore(target, val);
                else if (subChoice == 2) list.insertAfter(target, val);
                else cout << "Invalid option.\n";
                break;
            case 4:
                list.deleteFromBeginning();
                break;
            case 5:
                list.deleteFromEnd();
                break;
            case 6:
                cout << "Enter node value to delete: ";
                cin >> target;
                list.deleteSpecific(target);
                break;
            case 7:
                cout << "Enter node value to search: ";
                cin >> target;
                list.search(target);
                break;
            case 8:
                list.display();
                break;
            case 9:
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}