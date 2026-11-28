
#include "../include/DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>

using namespace std;

// Remove extra whitespace, including Windows line endings.
string trim(const string& value) {
    size_t start = value.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = value.find_last_not_of(" \t\r\n");

    return value.substr(start, end - start + 1);
}

// Constructor

// Constructor
DepartmentTree::DepartmentTree() {
    root = nullptr;
}

// Destructor
DepartmentTree::~DepartmentTree() {
    destroyTree(root);
}

// Recursively release all department nodes.
void DepartmentTree::destroyTree(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }

    for (DepartmentNode* child : node->children) {
        destroyTree(child);
    }

    delete node;
}


// Add a department to the tree.
bool DepartmentTree::addDepartment(
    const string& name,
    const string& parentName,
    string* errorMessage
) {
    if (name.empty() || parentName.empty()) {
        if (errorMessage)
            *errorMessage = "Department name or parent cannot be blank.";
        return false;
    }

    // Check for duplicate department names.
    queue<DepartmentNode*> checkQueue;

    if (root != nullptr) {
        checkQueue.push(root);
    }

    while (!checkQueue.empty()) {
        DepartmentNode* current = checkQueue.front();
        checkQueue.pop();

        if (current->name == name) {
            if (errorMessage)
                *errorMessage = "Department already exists: " + name;
            return false;
        }

        for (DepartmentNode* child : current->children) {
            checkQueue.push(child);
        }
    }

    // Add the root department.
    if (parentName == "NONE") {
        if (root == nullptr) {
            root = new DepartmentNode(name);
            return true;
        }

        if (errorMessage)
            *errorMessage = "Root department already exists.";
        return false;
    }

    // Find the parent and add the department.
    queue<DepartmentNode*> q;

    if (root != nullptr) {
        q.push(root);
    }

    while (!q.empty()) {
        DepartmentNode* current = q.front();
        q.pop();

        if (current->name == parentName) {
            DepartmentNode* newNode = new DepartmentNode(name);
            newNode->parent = current;
            current->children.push_back(newNode);

            return true;
        }

        for (DepartmentNode* child : current->children) {
            q.push(child);
        }
    }

    if (errorMessage)
        *errorMessage = "Parent department not found: " + parentName;

    return false;
}

// Search for a department and display its details.
void DepartmentTree::searchDepartment(const string& name) const {
    if (root == nullptr) {
        cout << "No departments are loaded." << endl;
        return;
    }

    queue<DepartmentNode*> q;
    q.push(root);

    while (!q.empty()) {
        DepartmentNode* current = q.front();
        q.pop();

        if (current->name == name) {
            int depth = 0;
            DepartmentNode* parent = current->parent;

            while (parent != nullptr) {
                depth++;
                parent = parent->parent;
            }

            cout << "\nDepartment Found" << endl;
            cout << "Name: " << current->name << endl;
            cout << "Parent: ";

            if (current->parent != nullptr) {
                cout << current->parent->name << endl;
            }
            else {
                cout << "None (Root)" << endl;
            }

            cout << "Number of children: "
                 << current->children.size() << endl;

            cout << "Depth: " << depth << endl;
            return;
        }

        for (DepartmentNode* child : current->children) {
            q.push(child);
        }
    }

    cout << "Department not found: " << name << endl;
}

// Load departments from a file and report invalid records.
void DepartmentTree::loadDepartments(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open departments file: "
             << filename << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    while (getline(file, line)) {
        lineNumber++;

        line = trim(line);

        // Skip blank lines and comments.
        if (line.empty() || line[0] == '#') {
            continue;
        }

        stringstream ss(line);
        string departmentName;
        string parentName;
        string extraField;

        // Validate the two required fields.
        if (!getline(ss, departmentName, '|') ||
            !getline(ss, parentName, '|') ||
            getline(ss, extraField, '|')) {

            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Invalid format. Expected DepartmentName|ParentName."
                 << endl;
            rejected++;
            continue;
        }

        departmentName = trim(departmentName);
        parentName = trim(parentName);

        if (departmentName.empty() || parentName.empty()) {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Department name or parent name is blank."
                 << endl;
            rejected++;
            continue;
        }

        // The first valid department must be the root.
        if (root == nullptr && parentName != "NONE") {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": First department must have parent NONE."
                 << endl;
            rejected++;
            continue;
        }

        // Add the department and capture its specific rejection reason.
        string errorMessage;

        if (addDepartment(departmentName, parentName, &errorMessage)) {
            accepted++;
        }
        else {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": " << errorMessage << endl;
            rejected++;
        }
    }

    cout << "\nDepartment loading summary for "
         << filename << ":" << endl;
    cout << "Departments loaded: " << accepted << endl;
    cout << "Departments rejected: " << rejected << endl;

    file.close();
}

// Preorder: root -> children
void DepartmentTree::preorderTraversal(
    DepartmentNode* node, int depth
) const {
    if (node == nullptr) {
        return;
    }

    // Indent each department based on its depth.
    for (int i = 0; i < depth; i++) {
        cout << "    ";
    }

    cout << node->name << endl;

    for (DepartmentNode* child : node->children) {
        preorderTraversal(child, depth + 1);
    }
}

// Postorder: children -> root
void DepartmentTree::postorderTraversal(DepartmentNode* node) const {
    if (node == nullptr) {
        return;
    }

    for (DepartmentNode* child : node->children) {
        postorderTraversal(child);
    }

    cout << node->name << endl;
}

// Level-order: Visit one level at a time.
void DepartmentTree::levelOrderTraversal() const {
    if (root == nullptr) {
        cout << "No departments are loaded." << endl;
        return;
    }

    queue<DepartmentNode*> q;
    q.push(root);

    while (!q.empty()) {
        DepartmentNode* current = q.front();
        q.pop();

        cout << current->name << endl;

        for (DepartmentNode* child : current->children) {
            q.push(child);
        }
    }
}

// Count all departments.
int DepartmentTree::countDepartments() const {
    if (root == nullptr) {
        return 0;
    }

    int count = 1;

    queue<DepartmentNode*> q;
    q.push(root);

    while (!q.empty()) {
        DepartmentNode* current = q.front();
        q.pop();

        for (DepartmentNode* child : current->children) {
            count++;
            q.push(child);
        }
    }

    return count;
}

// Count departments with no children (leaf nodes).
int DepartmentTree::countLeaves(DepartmentNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    if (node->children.empty()) {
        return 1;
    }

    int count = 0;

    for (DepartmentNode* child : node->children) {
        count += countLeaves(child);
    }

    return count;
}

// Calculate tree height.
int DepartmentTree::getHeight(DepartmentNode* node) const {
    if (node == nullptr) {
        return -1;
    }

    int maxHeight = -1;

    for (DepartmentNode* child : node->children) {
        int childHeight = getHeight(child);

        if (childHeight > maxHeight) {
            maxHeight = childHeight;
        }
    }

    return maxHeight + 1;
}

// Return the root.
DepartmentNode* DepartmentTree::getRoot() const {
    return root;
}
