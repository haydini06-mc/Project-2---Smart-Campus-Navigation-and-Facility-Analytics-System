/* Building list (insertion order), adjacency lists, add building/edge with validation,
 * degree, display, BFS, shortest path (Final), connectivity report (Final). */

#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H
#include <string>
#include <vector>

class CampusGraph {
private:
	std::vector<std::string> buildings;
	std::vector<std::vector<int>> adjacencyList;
	int connectionCount;

public:
	CampusGraph();
	bool addBuilding(const std::string& buildingName, std::string& error);
	int findBuilding(const std::string& buildingName) const;
	const std::string& getBuildingName(int index) const;
	bool addConnection(const std::string& building1, const std::string& building2, std::string& error);
	int getDegree(const std::string& buildingName) const;
	int buildingCount() const;
	int numConnections() const;
	void display() const; // Prints buildings in insertion order with neighbors in neighbor order

	// Prints total buildings, total connections, and every building's degree
	void displayCountsAndDegrees() const;

	// Prints reachable buildings in visit order with distances, plus "Reachable: X of Y"
	void bfsReachable(const std::string& startBuilding) const;

	// Final (BFS-4, BFS-5): prints a fewest-connections path from start to destination,
	// one building per line, then the connection count. Reports unknown buildings
	// and the no-path case. Ties follow neighbor insertion order.
	void shortestPath(const std::string& startBuilding, const std::string& destBuilding) const;

	// Final (RPT-2): totals, every building tied for highest degree, isolated
	// buildings, and the number of connected components.
	void displayConnectivityReport() const;

private:
	// Result of one BFS run. Arrays are indexed by building index.
	// distance and parent are -1 for buildings the BFS never reached.
	struct BfsResult {
		std::vector<int> order;     // buildings in visit order (start first)
		std::vector<int> distance;  // connections from the start
		std::vector<int> parent;    // previous building on the path from the start
	};

	// Shared BFS: queue + visited, marked when a building is enqueued.
	// Used by reachability, shortest path, and the connectivity report.
	BfsResult bfsFrom(int startIndex) const;

	// Counts connected components by running bfsFrom from each unvisited building.
	int countComponents() const;
};

#endif // CAMPUSGRAPH_H