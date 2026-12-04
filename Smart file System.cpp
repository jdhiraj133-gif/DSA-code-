#include <iostream>
#include <queue>
#include <string>
using namespace std;

// Tree Node for folders
struct Folder {
    string name;
    Folder* firstChild;
    Folder* nextSibling;

    Folder(string n) {
        name = n;
        firstChild = NULL;
        nextSibling = NULL;
    }
};

// BST Node for files
struct File {
    string name;
    File* left;
    File* right;

    File(string n) {
        name = n;
        left = right = NULL;
    }
};

// Binary Heap for task scheduling
struct Task {
    string name;
    int priority;
};

class FileSystem {
private:
    Folder* root;
    File* bstRoot;
    priority_queue<pair<int, string>> tasks;

    // Insert file into BST
    File* insertFile(File* node, string name) {
        if (node == NULL)
            return new File(name);

        if (name < node->name)
            node->left = insertFile(node->left, name);
        else if (name > node->name)
            node->right = insertFile(node->right, name);

        return node;
    }

    // Search file in BST
    bool searchFile(File* node, string name) {
        if (node == NULL)
            return false;

        if (node->name == name)
            return true;

        if (name < node->name)
            return searchFile(node->left, name);

        return searchFile(node->right, name);
    }

    void preorder(Folder* node) {
        if (node == NULL) return;

        cout << node->name << " ";
        preorder(node->firstChild);

        Folder* sibling = node->nextSibling;
        if (sibling)
            preorder(sibling);
    }

    void inorder(File* node) {
        if (node == NULL) return;
        inorder(node->left);
        cout << node->name << " ";
        inorder(node->right);
    }

    void postorder(Folder* node) {
        if (node == NULL) return;

        Folder* child = node->firstChild;
        while (child) {
            Folder* next = child->nextSibling;
            postorder(child);
            child = next;
        }
        cout << node->name << " ";
    }

    void deleteTree(Folder* node) {
        if (!node) return;

        deleteTree(node->firstChild);
        deleteTree(node->nextSibling);
        delete node;
    }

public:
    FileSystem() {
        root = new Folder("Root");
        bstRoot = NULL;
    }

    // Create folder
    void createFolder(string name) {
        Folder* newFolder = new Folder(name);

        if (root->firstChild == NULL) {
            root->firstChild = newFolder;
        } else {
            Folder* temp = root->firstChild;
            while (temp->nextSibling)
                temp = temp->nextSibling;

            temp->nextSibling = newFolder;
        }

        cout << "Folder created successfully!\n";
    }

    // Display directory using preorder
    void displayFolders() {
        cout << "Directory Structure: ";
        preorder(root);
        cout << endl;
    }

    // Insert file
    void addFile(string name) {
        bstRoot = insertFile(bstRoot, name);
        cout << "File added successfully!\n";
    }

    // Search file
    void search(string name) {
        if (searchFile(bstRoot, name))
            cout << "File found: " << name << endl;
        else
            cout << "File not found!\n";
    }

    // Display files using inorder
    void displayFiles() {
        cout << "Files (Inorder): ";
        inorder(bstRoot);
        cout << endl;
    }

    // Postorder traversal
    void displayPostorder() {
        cout << "Postorder: ";
        postorder(root);
        cout << endl;
    }

    // Level order traversal
    void levelOrder() {
        queue<Folder*> q;
        q.push(root);

        cout << "Level Order: ";

        while (!q.empty()) {
            Folder* current = q.front();
            q.pop();

            cout << current->name << " ";

            Folder* child = current->firstChild;
            while (child) {
                q.push(child);
                child = child->nextSibling;
            }
        }
        cout << endl;
    }

    // Add task to Binary Heap
    void addTask(string name, int priority) {
        tasks.push({priority, name});
        cout << "Task added successfully!\n";
    }

    // Execute highest priority task
    void executeTask() {
        if (tasks.empty()) {
            cout << "No tasks available!\n";
            return;
        }

        cout << "Executing Task: "
             << tasks.top().second
             << " | Priority: "
             << tasks.top().first << endl;

        tasks.pop();
    }

    ~FileSystem() {
        deleteTree(root);
    }
};

int main() {
    FileSystem fs;
    int choice, priority;
    string name;

    do {
        cout << "\n===== SMART FILE MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Folder\n";
        cout << "2. Display Folders (Preorder)\n";
        cout << "3. Add File\n";
        cout << "4. Search File\n";
        cout << "5. Display Files (Inorder)\n";
        cout << "6. Display Folders (Postorder)\n";
        cout << "7. Display Folders (Level Order)\n";
        cout << "8. Add Priority Task\n";
        cout << "9. Execute Priority Task\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter folder name: ";
            cin >> name;
            fs.createFolder(name);
            break;

        case 2:
            fs.displayFolders();
            break;

        case 3:
            cout << "Enter file name: ";
            cin >> name;
            fs.addFile(name);
            break;

        case 4:
            cout << "Enter file name to search: ";
            cin >> name;
            fs.search(name);
            break;

        case 5:
            fs.displayFiles();
            break;

        case 6:
            fs.displayPostorder();
            break;

        case 7:
            fs.levelOrder();
            break;

        case 8:
            cout << "Enter task name: ";
            cin >> name;
            cout << "Enter priority: ";
            cin >> priority;
            fs.addTask(name, priority);
            break;

        case 9:
            fs.executeTask();
            break;

        case 0:
            cout << "Program exited successfully!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
