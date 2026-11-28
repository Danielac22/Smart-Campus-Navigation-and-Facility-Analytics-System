

#include <iostream>
#include <string>
#include <stdexcept>

#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "FacilitiesManager.h"

using namespace std;

// Get and validate the menu choice.
int getMenuChoice() {
    string input;

    cout << "\nEnter your choice: ";
    getline(cin, input);

    try {
        size_t position;
        int choice = stoi(input, &position);

        if (position != input.length()) {
            return -1;
        }

        return choice;
    }
    catch (const invalid_argument&) {
        return -1;
    }
    catch (const out_of_range&) {
        return -1;
    }
}

// Display the final main menu.
void displayMenu() {
    cout << "\n========================================\n";
    cout << "   SMART CAMPUS NAVIGATION SYSTEM\n";
    cout << "========================================\n";

    cout << "1. View all facilities\n";
    cout << "2. Search facility by ID\n";
    cout << "3. Search facility by name\n";
    cout << "4. Search facility by category\n";
    cout << "5. View campus graph\n";
    cout << "6. Display graph counts and degrees\n";
    cout << "7. Find reachable buildings (BFS)\n";
    cout << "8. Find shortest path (BFS)\n";
    cout << "9. Add department\n";
    cout << "10. Search department\n";
    cout << "11. Display department hierarchy\n";
    cout << "12. Preorder traversal\n";
    cout << "13. Postorder traversal\n";
    cout << "14. Level-order traversal\n";
    cout << "15. Department statistics\n";
    cout << "16. Facility category report\n";
    cout << "17. Graph connectivity report\n";
    cout << "18. Exit\n";

    cout << "========================================\n";
}

int main() {
    // Create system components.
    FacilityManager facilitiesManager;
    CampusGraph campusGraph;
    DepartmentTree departmentTree;

    cout << "Loading Smart Campus Navigation System...\n\n";

    // Load project data.
    campusGraph.loadBuildings("data/buildings.txt");
    campusGraph.loadConnections("data/connections.txt");
    facilitiesManager.loadFacilities("data/facilities.txt");
    departmentTree.loadDepartments("data/departments.txt");

    cout << "\nSmart Campus Navigation System loaded.\n";

    int choice;

    // Repeat menu until the user exits.
    do {
        displayMenu();
        choice = getMenuChoice();

        switch (choice) {

        case 1:
            facilitiesManager.displayAllFacilities();
            break;

        case 2: {
            string id;

            cout << "Enter facility ID: ";
            getline(cin, id);

            if (id.empty()) {
                cout << "Facility ID cannot be blank.\n";
            }
            else {
                facilitiesManager.searchByID(id);
            }
            break;
        }

        case 3: {
            string name;

            cout << "Enter facility name: ";
            getline(cin, name);

            if (name.empty()) {
                cout << "Facility name cannot be blank.\n";
            }
            else {
                facilitiesManager.searchByName(name);
            }
            break;
        }

        case 4: {
            string category;

            cout << "Enter facility category: ";
            getline(cin, category);

            if (category.empty()) {
                cout << "Facility category cannot be blank.\n";
            }
            else {
                facilitiesManager.searchByCategory(category);
            }
            break;
        }

        case 5:
            campusGraph.displayGraph();
            break;

        case 6:
            campusGraph.displayGraphStats();
            break;

        case 7: {
            string building;

            cout << "Enter starting building: ";
            getline(cin, building);

            if (building.empty()) {
                cout << "Building name cannot be blank.\n";
            }
            else {
                campusGraph.bfsReachable(building);
            }
            break;
        }

        case 8: {
            string start;
            string destination;

            cout << "Enter starting building: ";
            getline(cin, start);

            cout << "Enter destination building: ";
            getline(cin, destination);

            if (start.empty() || destination.empty()) {
                cout << "Building names cannot be blank.\n";
            }
            else {
                campusGraph.shortestPath(start, destination);
            }
            break;
        }

        case 9: {
            string name;
            string parent;

            cout << "Enter new department name: ";
            getline(cin, name);

            if (name.empty()) {
                cout << "Department name cannot be blank.\n";
                break;
            }

            if (departmentTree.getRoot() == nullptr) {
                parent = "NONE";
            }
            else {
                cout << "Enter parent department name: ";
                getline(cin, parent);
            }

            if (parent.empty()) {
                cout << "Parent department name cannot be blank.\n";
                break;
            }

            string errorMessage;

            if (departmentTree.addDepartment(name, parent, &errorMessage)) {
                cout << "Department added successfully.\n";
            }
            else {
                cout << "Error: " << errorMessage << endl;
            }

            break;
        }

        case 10: {
            string name;

            cout << "Enter department name to search: ";
            getline(cin, name);

            if (name.empty()) {
                cout << "Department name cannot be blank.\n";
            }
            else {
                departmentTree.searchDepartment(name);
            }
            break;
        }

        case 11:
            cout << "\nDEPARTMENT HIERARCHY\n";

            if (departmentTree.getRoot() == nullptr) {
                cout << "No departments are loaded.\n";
            }
            else {
                departmentTree.preorderTraversal(
                    departmentTree.getRoot()
                );
            }
            break;

        case 12:
            cout << "\nDEPARTMENT PREORDER TRAVERSAL\n";

            departmentTree.preorderTraversal(
                departmentTree.getRoot()
            );
            break;

        case 13:
            cout << "\nDEPARTMENT POSTORDER TRAVERSAL\n";

            departmentTree.postorderTraversal(
                departmentTree.getRoot()
            );
            break;

        case 14:
            cout << "\nDEPARTMENT LEVEL-ORDER TRAVERSAL\n";

            departmentTree.levelOrderTraversal();
            break;

        case 15: {
            DepartmentNode* root = departmentTree.getRoot();

            cout << "\nDEPARTMENT STATISTICS\n";

            if (root == nullptr) {
                cout << "No departments are loaded.\n";
            }
            else {
                cout << "Total departments: "
                     << departmentTree.countDepartments() << endl;

                cout << "Leaf departments: "
                     << departmentTree.countLeaves(root) << endl;

                cout << "Height of the department tree: "
                     << departmentTree.getHeight(root) << endl;
            }
            break;
        }

        case 16:
            facilitiesManager.categoryReport();
            break;

        case 17:
            campusGraph.connectivityReport();
            break;

        case 18:
            cout << "Exiting Smart Campus System.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }

    } while (choice != 18);

    return 0;
}
