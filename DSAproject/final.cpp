#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <queue>
#include <fstream>
using namespace std;

//====================
// Module 1: User Collaboration (Queue + HashMap)
//====================
struct Edit {
    string username;
    string content;
    int priority;
    Edit(string u, string c, int p) : username(u), content(c), priority(p) {}
};

struct ComparePriority {
    bool operator()(Edit const& a, Edit const& b) {
        return a.priority > b.priority; 
    }
};

priority_queue<Edit, vector<Edit>, ComparePriority> editQueue;
unordered_map<string, bool> userStatus;

void simulateEdit(const string& user, const string& text, int priority) {
    if (!userStatus[user]) {
        userStatus[user] = true;
        editQueue.push(Edit(user, text, priority));
        cout << user << " submitted edit with priority " << priority << ".\n";
        userStatus[user] = false;
    } else {
        cout << user << " is already editing.\n";
    }
}

//====================
// Module 2: Document Storage & Editing (Linked List + Stack)
//====================
struct Node {
    string Data;
    Node* next = nullptr;
};

Node* first = nullptr;
Node* last = nullptr;

enum ActionType { INSERT, DELETE };
struct Action {
    ActionType type;
    string value;
};

stack<Action> undoStack, redoStack;

void insertAtLast(string text, bool record = true) {
    Node* temp = new Node{ text };
    if (!first) first = last = temp;
    else {
        last->next = temp;
        last = temp;
    }
    if (record) undoStack.push({ INSERT, text });
}

void deleteAtLast(bool record = true) {
    if (!first) return;
    Node* curr = first;
    Node* prev = nullptr;
    while (curr->next) {
        prev = curr;
        curr = curr->next;
    }
    if (record) undoStack.push({ DELETE, curr->Data });
    if (!prev) first = last = nullptr;
    else {
        prev->next = nullptr;
        last = prev;
    }
    delete curr;
}

void undo() {
    if (undoStack.empty()) {
        cout << "Nothing to undo.\n";
        return;
    }
    Action act = undoStack.top(); undoStack.pop();
    if (act.type == INSERT) deleteAtLast(false);
    else if (act.type == DELETE) insertAtLast(act.value, false);
    redoStack.push(act);
}

void redo() {
    if (redoStack.empty()) {
        cout << "Nothing to redo.\n";
        return;
    }
    Action act = redoStack.top(); redoStack.pop();
    if (act.type == INSERT) insertAtLast(act.value);
    else if (act.type == DELETE) deleteAtLast();
}

//====================
// Module 3: Version Control & Formatting (BST + HashMap)
//====================
class LineNode {
public:
    int lineNumber;
    string content;
    LineNode* left = nullptr;
    LineNode* right = nullptr;
    LineNode(int line, string text) : lineNumber(line), content(text) {}
};

LineNode* insertLine(LineNode* root, int line, string text) {
    if (!root) return new LineNode(line, text);
    if (line < root->lineNumber) root->left = insertLine(root->left, line, text);
    else if (line > root->lineNumber) root->right = insertLine(root->right, line, text);
    else root->content = text;
    return root;
}

void showBST(LineNode* root) {
    if (!root) return;
    showBST(root->left);
    cout << root->lineNumber << ": " << root->content << endl;
    showBST(root->right);
}

unordered_map<int, string> formattingMap;

void setFormat(int line, string style) {
    formattingMap[line] = style;
}

void showFormatting() {
    cout << "\n--- Formatting Styles ---\n";
    for (auto& f : formattingMap) {
        cout << "Line " << f.first << ": " << f.second << endl;
    }
    cout << "--------------------------\n";
}

//====================
// Module 4: File I/O + Document Print
//====================
void saveToFile(string filename) {
    ofstream file(filename);
    Node* temp = first;
    while (temp) {
        file << temp->Data << endl;
        temp = temp->next;
    }
    file.close();
    cout << "Saved to " << filename << endl;
}

void loadFromFile(string filename) {
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        insertAtLast(line);
    }
    file.close();
    cout << "Loaded from " << filename << endl;
}

void printDocument() {
    cout << "\n--- Document Content ---\n";
    Node* temp = first;
    while (temp) {
        cout << temp->Data << endl;
        temp = temp->next;
    }
    cout << "------------------------\n";
}

//====================
//Security: Simple Login (Hardcoded)
//====================
unordered_map<string, string> userDB;

bool login(string user, string pass) {
    return userDB.count(user) && userDB[user] == pass;
}

//====================
// Main
//====================
int main() {
    
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    if (!(username == "admin" && password == "123")) {
        cout << "Access Denied.\n";
        return 0;
    }

    cout << "Login Successful!\n";
    cin.ignore(); 

    int choice;
    string text, user = "admin";
    LineNode* bstRoot = nullptr;

    do {
        cout << "\n1. Add Line\n2. Delete Last Line\n3. Undo\n4. Redo\n5. Print Document\n";
        cout << "6. Format Line\n7. Show Formatting\n8. Save File\n9. Load File\n";
        cout << "10. BST Add Line\n11. Show BST\n12. Simulate Edit\n0. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter line: ";
                getline(cin, text);
                insertAtLast(text);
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
            case 6: {
                int line;
                cout << "Line number: ";
                cin >> line;
                cin.ignore();
                cout << "Style (bold/italic/header): ";
                getline(cin, text);
                setFormat(line, text);
                break;
            }
            case 7:
                showFormatting();
                break;
            case 8:
                saveToFile("output.txt");
                break;
            case 9:
                loadFromFile("output.txt");
                break;
            case 10: {
                int line;
                cout << "Line number: ";
                cin >> line;
                cin.ignore();
                cout << "Content: ";
                getline(cin, text);
                bstRoot = insertLine(bstRoot, line, text);
                break;
            }
            case 11:
                showBST(bstRoot);
                break;
            case 12:
                cout << "Enter edit: ";
                getline(cin, text);
                simulateEdit(user, text, rand() % 100);
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
