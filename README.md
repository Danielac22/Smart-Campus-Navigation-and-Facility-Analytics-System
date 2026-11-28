# Smart Campus Navigation and Facility Analytics System

**Project 2 - Milestone 1**

## Project Overview

This project is a C++ program that helps organize information about a university campus. It uses different data structures to manage facilities, show connections between campus buildings, and organize academic departments.

Users can look up facilities, view reports, find paths between buildings, and add or search for departments.

## Data Structures Used

### 1. Custom Hash Table

- Stores facility information using facility IDs.
- Allows users to search for facilities.
- Keeps track of hash table collisions.

### 2. Campus Graph

- Stores campus buildings and the connections between them.
- Uses an adjacency list to keep track of which buildings are connected.
- Displays the campus graph and its statistics.
- Uses BFS to find which buildings can be reached from a starting building.
- Finds the shortest path between two buildings.
- Reports graph connectivity, isolated buildings, and connected components.

### 3. Department Tree

- Stores the university's department structure.
- Allows users to add and search for departments.
- Displays departments using preorder, postorder, and level-order traversal.
- Shows the total number of departments, leaves, and the tree height.
- Includes a destructor to free the memory used by the tree.

## Application Features

- Loads buildings, connections, facilities, and departments from text files.
- Displays all facilities.
- Searches for facilities by ID, name, or category.
- Shows a report of facility categories and their counts.
- Displays campus buildings and their connections.
- Shows graph statistics and connectivity information.
- Uses BFS to find reachable buildings.
- Finds the shortest path between buildings.
- Allows users to add and search for departments.
- Displays the department tree in three different traversal orders.
- Shows department tree statistics.
- Checks for invalid input, duplicate records, and missing references.

## Main Menu

The program provides the following options:

1. View all facilities
2. Search facility by ID
3. Search facility by name
4. Search facility by category
5. View campus graph
6. Display graph counts and degrees
7. Find reachable buildings (BFS)
8. Find shortest path (BFS)
9. Add department
10. Search department
11. Display department hierarchy
12. Preorder traversal
13. Postorder traversal
14. Level-order traversal
15. Department statistics
16. Facility category report
17. Graph connectivity report
18. Exit

## Project File Structure

   text
Smart-Campus-Navigation-and-Facility-Analytics-System/
|
|-- data/
|   |-- buildings.txt
|   |-- connections.txt
|   |-- facilities.txt
|   |-- departments.txt
|
|-- include/
|   |-- CampusGraph.h
|   |-- DepartmentTree.h
|   |-- Facilities.h
|   |-- FacilitiesManager.h
|   |-- HashTable.h
|
|-- src/
|   |-- CampusGraph.cpp
|   |-- DepartmentTree.cpp
|   |-- FacilitiesManager.cpp
|   |-- HashTable.cpp
|
|-- tests/
|   |-- CampusGraphTest.cpp
|   |-- DepartmentTreeEdgeTest.cpp
|   |-- DepartmentTreeTest.cpp
|   |-- FacilitiesTest.cpp
|
|-- testdata/
|   |-- CONTRIBUTIONS.txt
|   |-- design_document.txt
|   |-- README.txt
|
|-- main.cpp
|-- README.md
|-- test_results.txt
|-- .gitignore


## Compilation and Execution

The project is written in C++ and can be compiled using g++.

From the main project folder, run:

   bash
g++ -Wall -Wextra -g -Iinclude main.cpp src/*.cpp -o SmartCampus.exe


To start the program in PowerShell:

  powershell
.\SmartCampus.exe


The program loads its information from the text files in the `data/` folder.

## Testing

We created separate test files to check the facility manager, campus graph, and department tree.

The tests can be compiled from the main project folder using the following commands.

**Campus Graph**

   bash
g++ -Wall -Wextra -g -Iinclude src/CampusGraph.cpp tests/CampusGraphTest.cpp -o CampusGraphTest.exe


**Department Tree**

   bash
g++ -Wall -Wextra -g -Iinclude src/DepartmentTree.cpp tests/DepartmentTreeTest.cpp -o DepartmentTreeTest.exe


**Department Tree Edge Cases**

  bash
g++ -Wall -Wextra -g -Iinclude src/DepartmentTree.cpp tests/DepartmentTreeEdgeTest.cpp -o DepartmentTreeEdgeTest.exe


**Facilities**

  bash
g++ -Wall -Wextra -g -Iinclude src/FacilitiesManager.cpp src/HashTable.cpp tests/FacilitiesTest.cpp -o FacilitiesTest.exe


The results from our testing are recorded in `test_results.txt`.

## Team Contributions

- **Member A - Lucy Naggayi:** Worked on the facility database, custom hash table, and facility ID searches.
- **Member B - Catarina Antonio:** Worked on the campus graph, building connections, graph statistics, BFS, and graph testing.
- **Member C - Daniela Cortez:** Worked on the department tree, adding and searching departments, tree traversals, and department statistics.

## Additional Information

The program gets its information from text files in the `data/` folder instead of having all the records built into the code. It also checks for problems such as invalid records, duplicate entries, missing files, and references to buildings or departments that do not exist.

Our team worked on the project through GitHub, with each member responsible for developing and testing their assigned part.