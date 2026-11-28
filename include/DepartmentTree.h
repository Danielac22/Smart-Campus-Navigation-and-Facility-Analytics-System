
#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>

struct DepartmentNode {
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;

    DepartmentNode(const std::string& departmentName)
        : name(departmentName), parent(nullptr) {}
};

class DepartmentTree {
private:
    DepartmentNode* root;

    void destroyTree(DepartmentNode* node);

public:
    DepartmentTree();
    ~DepartmentTree();

    bool addDepartment(const std::string& name, const std::string& parentName,
                       std::string* errorMessage = nullptr);

    void loadDepartments(const std::string& filename);
    void searchDepartment(const std::string& name) const;

    void preorderTraversal(DepartmentNode* node, int depth = 0) const;
    void postorderTraversal(DepartmentNode* node) const;
    void levelOrderTraversal() const;

    int countDepartments() const;
    int countLeaves(DepartmentNode* node) const;
    int getHeight(DepartmentNode* node) const;

    DepartmentNode* getRoot() const;
};

#endif
