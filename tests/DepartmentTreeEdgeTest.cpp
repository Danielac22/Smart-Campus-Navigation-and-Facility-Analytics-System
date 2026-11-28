
#include "DepartmentTree.h"
#include <iostream>

using namespace std;

int main()
{
    cout << "===== EMPTY TREE TEST =====" << endl;

    DepartmentTree emptyTree;

    cout << "Department count: " << emptyTree.countDepartments() << endl;
    cout << "Leaf count: " << emptyTree.countLeaves(emptyTree.getRoot()) << endl;
    cout << "Height: " << emptyTree.getHeight(emptyTree.getRoot()) << endl;

    emptyTree.levelOrderTraversal();

    cout << "\n===== ROOT-ONLY TREE TEST =====" << endl;

    DepartmentTree rootTree;

    if (!rootTree.addDepartment("University", "NONE"))
    {
        cout << "Failed to add root." << endl;
        return 1;
    }

    cout << "Department count: " << rootTree.countDepartments() << endl;
    cout << "Leaf count: " << rootTree.countLeaves(rootTree.getRoot()) << endl;
    cout << "Height: " << rootTree.getHeight(rootTree.getRoot()) << endl;

    rootTree.preorderTraversal(rootTree.getRoot());
    rootTree.postorderTraversal(rootTree.getRoot());
    rootTree.levelOrderTraversal();

    cout << "\nAll edge-case tests completed." << endl;

    return 0;
}