#include "CampusGraph.h"
#include "Utils.h"

#include <iostream>
#include <queue>
#include <stdexcept>

CampusGraph::CampusGraph() : connectionCount(0) {}

// Adds a building if its trimmed name is nonempty and not already present (case-insensitive).
// Keeps the spelling from the first accepted record. On failure, fills 'error'.
bool CampusGraph::addBuilding(const std::string& buildingName, std::string& error) {
	std::string name = trim(buildingName);
	if (name.empty()) {
		error = "building name is empty";
		return false;
	}
	if (findBuilding(name) != -1) {
		error = "duplicate building '" + name + "'";
		return false;
	}
	buildings.push_back(name);
	adjacencyList.push_back(std::vector<int>());
	return true;
}

// Returns the index of a building (trimmed, case-insensitive), or -1 if not found.
int CampusGraph::findBuilding(const std::string& buildingName) const {
	std::string trimmedName = trim(buildingName);
	for (size_t i = 0; i < buildings.size(); ++i) {
		if (equalsIgnoreCase(trimmedName, buildings[i])) {
			return static_cast<int>(i);
		}
	}
	return -1; // Building not found
}

// Returns the stored spelling of the building at an index.
const std::string& CampusGraph::getBuildingName(int index) const {
	if (index < 0 || index >= static_cast<int>(buildings.size())) {
		throw std::out_of_range("Index out of range");
	}
	return buildings[index];
}

// Adds an undirected connection between two existing buildings.
// Rejects empty names, unknown buildings, self-connections, and duplicates
// (including reversed ones). Counts the connection once. On failure, fills 'error'.
bool CampusGraph::addConnection(const std::string& building1, const std::string& building2, std::string& error) {
	std::string name1 = trim(building1);
	std::string name2 = trim(building2);
	if (name1.empty() || name2.empty()) {
		error = "empty required field";
		return false;
	}

	int index1 = findBuilding(name1);
	int index2 = findBuilding(name2);
	if (index1 == -1) {
		error = "unknown building '" + name1 + "'";
		return false;
	}
	if (index2 == -1) {
		error = "unknown building '" + name2 + "'";
		return false;
	}
	if (index1 == index2) {
		error = "cannot connect a building to itself";
		return false;
	}
	for (int neighbor : adjacencyList[index1]) {
		if (neighbor == index2) {
			error = "duplicate connection '" + name1 + "|" + name2 + "'";
			return false;
		}
	}

	adjacencyList[index1].push_back(index2);
	adjacencyList[index2].push_back(index1);
	connectionCount++;
	return true;
}

// Returns the number of neighbors of a building, or -1 if it is unknown.
int CampusGraph::getDegree(const std::string& buildingName) const {
	int index = findBuilding(buildingName);
	if (index == -1) {
		return -1; // Building not found
	}
	return static_cast<int>(adjacencyList[index].size());
}

// Returns the number of buildings.
int CampusGraph::buildingCount() const {
	return static_cast<int>(buildings.size());
}

// Returns the number of undirected connections (each counted once).
int CampusGraph::numConnections() const {
	return connectionCount;
}

// Prints each building in insertion order with its neighbors in neighbor order.
void CampusGraph::display() const {
	if (buildings.empty()) {
		std::cout << "No buildings are loaded." << std::endl;
		return;
	}
	for (size_t i = 0; i < buildings.size(); ++i) {
		std::cout << buildings[i] << ": ";
		if (adjacencyList[i].empty()) {
			std::cout << "(no connections)";
		}
		else {
			for (size_t j = 0; j < adjacencyList[i].size(); ++j) {
				if (j > 0) std::cout << ", ";
				std::cout << buildings[adjacencyList[i][j]];
			}
		}
		std::cout << std::endl;
	}
}

// Prints total buildings, total connections, and every building's degree.
void CampusGraph::displayCountsAndDegrees() const {
	std::cout << "Total buildings: " << buildingCount() << std::endl;
	std::cout << "Total connections: " << numConnections() << std::endl;
	for (const auto& building : buildings) {
		std::cout << building << ": Degree = " << getDegree(building) << std::endl;
	}
}

// ===================== BFS (new / changed) =====================================

// Runs one BFS from startIndex. A building is marked visited when it is added to
// the queue (not when removed), and neighbors are scanned in insertion order, so
// visit order, distances, and parents are deterministic.
CampusGraph::BfsResult CampusGraph::bfsFrom(int startIndex) const {
	BfsResult result;
	result.distance.assign(buildings.size(), -1);
	result.parent.assign(buildings.size(), -1);

	std::vector<bool> visited(buildings.size(), false);
	std::queue<int> q;
	q.push(startIndex);
	visited[startIndex] = true;
	result.distance[startIndex] = 0;

	while (!q.empty()) {
		int current = q.front();
		q.pop();
		result.order.push_back(current);
		for (int neighbor : adjacencyList[current]) {
			if (!visited[neighbor]) {
				visited[neighbor] = true;
				result.distance[neighbor] = result.distance[current] + 1;
				result.parent[neighbor] = current;
				q.push(neighbor);
			}
		}
	}
	return result;
}

// Prints every building reachable from the start in BFS visit order with its
// distance, then "Reachable: X of Y". The start counts as reachable.
void CampusGraph::bfsReachable(const std::string& startBuilding) const {
	int startIndex = findBuilding(startBuilding);
	if (startIndex == -1) {
		std::cout << "Error: starting building '" << trim(startBuilding) << "' does not exist." << std::endl;
		return;
	}

	BfsResult result = bfsFrom(startIndex);
	for (int index : result.order) {
		std::cout << buildings[index] << " (Distance: " << result.distance[index] << ")" << std::endl;
	}
	std::cout << "Reachable: " << result.order.size() << " of " << buildingCount() << std::endl;
}

// Prints a fewest-connections path using the parent links from bfsFrom.
// Ties follow neighbor insertion order because parents are set at enqueue time.
void CampusGraph::shortestPath(const std::string& startBuilding, const std::string& destBuilding) const {
	int startIndex = findBuilding(startBuilding);
	int destIndex = findBuilding(destBuilding);

	// Identify every unknown building, then return to the menu.
	if (startIndex == -1 || destIndex == -1) {
		if (startIndex == -1) {
			std::cout << "Error: starting building '" << trim(startBuilding) << "' does not exist." << std::endl;
		}
		if (destIndex == -1) {
			std::cout << "Error: destination building '" << trim(destBuilding) << "' does not exist." << std::endl;
		}
		return;
	}

	BfsResult result = bfsFrom(startIndex);
	if (result.distance[destIndex] == -1) {
		std::cout << "No path exists between " << buildings[startIndex]
			<< " and " << buildings[destIndex] << "." << std::endl;
		return;
	}

	// Walk parents back from the destination, then print start -> destination.
	std::vector<int> path;
	for (int at = destIndex; at != -1; at = result.parent[at]) {
		path.push_back(at);
	}
	for (size_t i = path.size(); i > 0; --i) {
		std::cout << buildings[path[i - 1]] << std::endl;
	}
	std::cout << "Number of connections: " << result.distance[destIndex] << std::endl;
}

// Counts connected components: run BFS from each building not yet reached.
// An isolated building is a component by itself.
int CampusGraph::countComponents() const {
	std::vector<bool> seen(buildings.size(), false);
	int components = 0;
	for (size_t i = 0; i < buildings.size(); ++i) {
		if (seen[i]) continue;
		components++;
		BfsResult result = bfsFrom(static_cast<int>(i));
		for (int index : result.order) {
			seen[index] = true;
		}
	}
	return components;
}

// Prints the graph connectivity report (RPT-2), all computed from the loaded graph.
void CampusGraph::displayConnectivityReport() const {
	if (buildings.empty()) {
		std::cout << "No buildings are loaded." << std::endl;
		std::cout << "Total buildings: 0" << std::endl;
		std::cout << "Total connections: 0" << std::endl;
		std::cout << "Connected components: 0" << std::endl;
		return;
	}

	size_t maxDegree = 0;
	for (const auto& neighbors : adjacencyList) {
		if (neighbors.size() > maxDegree) maxDegree = neighbors.size();
	}

	std::string highest, isolated;
	for (size_t i = 0; i < buildings.size(); ++i) {
		if (adjacencyList[i].size() == maxDegree) {
			if (!highest.empty()) highest += ", ";
			highest += buildings[i];
		}
		if (adjacencyList[i].empty()) {
			if (!isolated.empty()) isolated += ", ";
			isolated += buildings[i];
		}
	}

	std::cout << "Total buildings: " << buildingCount() << std::endl;
	std::cout << "Total connections: " << numConnections() << std::endl;
	std::cout << "Highest degree (" << maxDegree << "): " << highest << std::endl;
	std::cout << "Isolated buildings: " << (isolated.empty() ? "None" : isolated) << std::endl;
	std::cout << "Connected components: " << countComponents() << std::endl;
}