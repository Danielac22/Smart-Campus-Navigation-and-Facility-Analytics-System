#include "../include/DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>

using namespace std;

//Constructor
DepartmentTree::DepartmentTree(){
    root = nullptr;
}

//find & add department to the tree

void DepartmentTree::addDepartment(const string& name, const string& parentName) {

    if (name.empty() || parentName.empty()) {
        cout << "Error: Department name and parent cannot be blank." << endl;
        return;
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
            cout << "Error: Department already exists: " << name << endl;
            return;
        }

        for (DepartmentNode* child : current->children) {
            checkQueue.push(child);
        }
    }

    // Add the root department.
    if (parentName == "NONE") {
        if (root == nullptr) {
            root = new DepartmentNode(name);
            cout << "Department added successfully." << endl;
        }
        else {
            cout << "Error: Root department already exists." << endl;
        }
        return;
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

            cout << "Department added successfully." << endl;
            return;
        }

        for (DepartmentNode* child : current->children) {
            q.push(child);
        }
    }

    cout << "Error: Parent department not found: " << parentName << endl;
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


// Load departments from a file
void DepartmentTree::loadDepartments(const string& filename){
    ifstream file(filename);

    if (!file.is_open()){
        cout<< " Error: Could not open departments file." << endl;
        return;
    }

    string line;

    while (getline(file, line)){
        if (line.empty() || line[0] == '#'){
            continue;
        }

        stringstream ss(line);

        string departmentName;
        string parentName;

        getline(ss, departmentName, '|');
        getline(ss, parentName);
        addDepartment(departmentName, parentName);

    }
    file.close();
}

// preorder root ->children
void DepartmentTree::preorderTraversal(DepartmentNode* node, int depth) const {

    if (node == nullptr) {
        return;
    }

    // Indent each department based on its depth.
    for (int i = 0; i < depth; i++) {
        cout << "  ";
    }

    cout << node->name << endl;

    for (DepartmentNode* child : node->children) {
        preorderTraversal(child, depth + 1);
    }
}

//Postorder: children ->root

void DepartmentTree::postorderTraversal(DepartmentNode* node) const{
    if (node == nullptr){
        return;
    }

    for (DepartmentNode* child : node->children){
        postorderTraversal(child);
    }

    cout << node->name<< endl;

    
}

// Level-order: Visit one level at a time
void DepartmentTree::levelOrderTraversal() const {

    if (root == nullptr) {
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

// Count all departments
int DepartmentTree::countDepartments() const {

    if (root == nullptr) {
        return 0;
    }

    int count = 1;

    // Use level-order traversal to count every node.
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

// Count departments with no children (leaf nodes)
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

// Calculate tree height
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

// Return the root
DepartmentNode* DepartmentTree::getRoot() const {
    return root;
}