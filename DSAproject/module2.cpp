#include <iostream>
#include <string>
using namespace std;

struct Node {
    string Data;
    Node* nextp = NULL;
};

Node* first = NULL;
Node* last = NULL;

enum ActionType { INSERT, DELETE };

struct Action {
    ActionType type;
    string value;
    int position;
};

class StackNode {
public:
    Action action;
    StackNode* next;
    StackNode(Action act) {
        action = act;
        next = NULL;
    }
};

class ActionStack {
    StackNode* head;
public:
    ActionStack() {
        head = NULL;
    }
    void push(Action act) {
        StackNode* temp = new StackNode(act);
        temp->next = head;
        head = temp;
    }
    Action pop() {
        if (head == NULL) throw runtime_error("Stack is empty");
        StackNode* temp = head;
        head = head->next;
        Action a = temp->action;
        delete temp;
        return a;
    }
    bool empty() {
        return head == NULL;
    }
};

ActionStack undoStack;
ActionStack redoStack;

void insertAtLast(string text, bool record = true) {
    Node* temp = new Node;
    temp->Data = text;
    if (first == NULL) {
        first = last = temp;
    } else {
        last->nextp = temp;
        last = temp;
    }
    if (record) {
        Action act = { INSERT, text, -1 };
        undoStack.push(act);
    }
}

void deleteAtLast(bool record = true) {
    if (first == NULL) return;
    Node* curr = first;
    Node* prev = NULL;
    while (curr->nextp != NULL) {
        prev = curr;
        curr = curr->nextp;
    }
    if (prev == NULL) {
        if (record) undoStack.push({ DELETE, first->Data, 0 });
        delete first;
        first = last = NULL;
    } else {
        if (record) undoStack.push({ DELETE, curr->Data, 0 });
        prev->nextp = NULL;
        last = prev;
        delete curr;
    }
}

void undo() {
    if (undoStack.empty()) {
        cout << "Nothing to undo." << endl;
        return;
    }
    Action act = undoStack.pop();
    if (act.type == INSERT) {
        deleteAtLast(false);
        redoStack.push(act);
    } else if (act.type == DELETE) {
        insertAtLast(act.value, false);
        redoStack.push(act);
    }
}

void redo() {
    if (redoStack.empty()) {
        cout << "Nothing to redo." << endl;
        return;
    }
    Action act = redoStack.pop();
    if (act.type == INSERT) {
        insertAtLast(act.value);
    } else if (act.type == DELETE) {
        deleteAtLast();
    }
}

void printDocument() {
    Node* temp = first;
    cout << "\n--- Document Content ---\n";
    while (temp != NULL) {
        cout << temp->Data << endl;
        temp = temp->nextp;
    }
    cout << "------------------------\n";
}

int main() {
    int choice;
    string line;

    do {
        cout << "\n1. Add Line\n2. Delete Last Line\n3. Undo\n4. Redo\n5. Print Document\n0. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
        case 1:
            cout << "Enter text: ";
            getline(cin, line);
            insertAtLast(line);
            break;
        case 2:
            deleteAtLast();
            break;
        case 3:
            undo();
            break;
        case 4:
            redo();
            break;
        case 5:
            printDocument();
            break;
        case 0:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}
