#include "Menu.h"
#include "Utils.h"

#include <iostream>
#include <string>

static std::string promptLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return trim(line);
}

static bool readInt(const std::string& prompt, int& value) {
    std::string line = promptLine(prompt);

    if (line.empty()) {
        return false;
    }

    try {
        size_t pos = 0;
        value = std::stoi(line, &pos);
        return pos == line.size();
    }
    catch (...) {
        return false;
    }
}

static void printMenu() {
    std::cout << "\n===== Smart Campus Menu =====\n"
        << " 1. View all facilities\n"
        << " 2. Search facility by ID\n"
        << " 3. Search facility by name\n"
        << " 4. Search facility by category\n"
        << " 5. View campus graph\n"
        << " 6. Display graph counts and degrees\n"
        << " 7. Find reachable buildings (BFS)\n"
        << " 8. Find shortest path (BFS)\n"
        << " 9. Add department\n"
        << "10. Search department\n"
        << "11. Display department hierarchy\n"
        << "12. Preorder traversal\n"
        << "13. Postorder traversal\n"
        << "14. Level-order traversal\n"
        << "15. Department statistics\n"
        << "16. Facility category report\n"
        << "17. Graph connectivity report\n"
        << "18. Exit\n";
}

void handleViewFacilities(const FacilityDatabase& db) {
    db.displayAll();
}

void handleSearchFacilityById(const FacilityDatabase& db) {
    std::string id = promptLine("Enter facility ID: ");

    if (id.empty()) {
        std::cout << "Error: ID cannot be blank.\n";
        return;
    }

    db.displayIdSearch(id);
}

void handleAddDepartment(DepartmentTree& tree) {
    std::string error;
    std::string name = promptLine("Enter new department name: ");

    if (name.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    if (tree.isEmpty()) {
        if (tree.addRoot(name, error)) {
            std::cout << "Added root department '" << name << "'.\n";
        }
        else {
            std::cout << "Error: " << error << ".\n";
        }
        return;
    }

    std::string parent = promptLine("Enter parent department name: ");

    if (parent.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    if (tree.addChild(name, parent, error)) {
        std::cout << "Added department '" << name << "'.\n";
    }
    else {
        std::cout << "Error: " << error << ". Tree unchanged.\n";
    }
}

void handleSearchDepartment(const DepartmentTree& tree) {
    std::string name = promptLine("Enter department name: ");

    if (name.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    if (tree.isEmpty()) {
        std::cout << "The department tree is empty.\n";
        return;
    }

    tree.displaySearchResult(name);
}

void handleBfsReachable(const CampusGraph& graph) {
    // Always ask for the name first so scripted input stays in sync even when
    // no buildings are loaded.
    std::string name = promptLine("Enter starting building: ");

    if (name.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    if (graph.buildingCount() == 0) {
        std::cout << "No buildings are loaded.\n";
        return;
    }

    graph.bfsReachable(name);
}

void handleSearchFacilityByName(const FacilityDatabase& db) {
    std::string name = promptLine("Enter facility name: ");
    if (name.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }
    db.displayNameSearch(name);
}

void handleSearchFacilityByCategory(const FacilityDatabase& db) {
    std::string category = promptLine("Enter facility category: ");
    if (category.empty()) {
        std::cout << "Error: category cannot be blank.\n";
        return;
    }
    db.displayCategorySearch(category);
}

// Member B: prompts for start and destination, then runs BFS shortest path.
void handleShortestPath(const CampusGraph& graph) {
    std::string start = promptLine("Enter starting building: ");
    if (start.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    std::string dest = promptLine("Enter destination building: ");
    if (dest.empty()) {
        std::cout << "Error: name cannot be blank.\n";
        return;
    }

    if (graph.buildingCount() == 0) {
        std::cout << "No buildings are loaded.\n";
        return;
    }

    graph.shortestPath(start, dest);
}

// ---- Main menu loop ----
void runMenu(FacilityDatabase& db, CampusGraph& graph, DepartmentTree& tree) {
    while (true) {
        printMenu();

        int choice = 0;

        if (!readInt("Enter choice: ", choice)) {
            if (std::cin.eof()) {
                return;
            }

            std::cout << "Error: please enter a number from 1 to 18.\n";
            continue;
        }

        switch (choice) {
        case 1:  handleViewFacilities(db); break;
        case 2:  handleSearchFacilityById(db); break;
        case 3:  handleSearchFacilityByName(db); break;
        case 4:  handleSearchFacilityByCategory(db); break;
        case 5:  graph.display(); break;
        case 6:  graph.displayCountsAndDegrees(); break;
        case 7:  handleBfsReachable(graph); break;
        case 8:  handleShortestPath(graph); break;
        case 9:  handleAddDepartment(tree); break;
        case 10: handleSearchDepartment(tree); break;
        case 11: tree.displayHierarchy(); break;
        case 12: tree.printSequence("Preorder traversal", tree.preorder()); break;
        case 13: tree.printSequence("Postorder traversal", tree.postorder()); break;
        case 14: tree.printSequence("Level-order traversal", tree.levelOrder()); break;
        case 15: tree.displayStats(); break;
        case 16: db.displayCategoryReport(); break;
        case 17: graph.displayConnectivityReport(); break;

        case 0:   // accepted as an extra exit for scripted tests (UI-7)
        case 18:
            std::cout << "Goodbye.\n";
            return;

        default:
            std::cout << "Error: please enter a number from 1 to 18.\n";
            break;
        }
    }
}

