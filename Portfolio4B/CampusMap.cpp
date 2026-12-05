#include "CampusMap.h"
#include <fstream>
#include <stdexcept>
#include <unordered_set>
#include <limits>

//loads buildings and weighted paths from a text file
void CampusMap::loadFromFile(
  const std::string& filename) {
  std::ifstream file(filename);
  if (!file) {
    throw std::runtime_error("Unable to open map file");
  }

  int buildingCount;
  int pathCount;
  if (!(file >> buildingCount >> pathCount) ||
      buildingCount < 0 || pathCount < 0) {
      throw std::runtime_error("Invalid map header");
  }
  Graph loadedGraph;
  std::unordered_set<std::string> buildings;
  //read each building and add it to the graph
  for (int i = 0; i < buildingCount; ++i) {
    std::string name;

    if (!(file >> name)) {
      throw std::runtime_error("Invalid building");
    }
    if (!buildings.insert(name).second) {
      throw std::runtime_error("Duplicate building");
    }
    loadedGraph.addVertex(name);
  }

  //read each path and its walking time
  for (int i = 0; i < pathCount; ++i) {
    std::string from;
    std::string to;
    int weight;
    if (!(file >> from >> to >> weight)) {
      throw std::runtime_error("Invalid path");
    }

    if (buildings.count(from) == 0 ||
      buildings.count(to) == 0) {
      throw std::runtime_error("Unknown building");
    }
    loadedGraph.addEdge(from, to, weight);
  }
  std::string extra;

  if (file >> extra) {
    throw std::runtime_error("Unexpected map data");
  }
  graph = loadedGraph;
}

//returns all buildings reachable from the starting building
std::vector<std::string> CampusMap::reachable(
  const std::string& from) const {
  return graph.bfs(from);
}

//checks whether the entire campus is connected
bool CampusMap::isFullyConnected() const {
  return graph.isConnected();
}

//finds the shortest route between 2 campus buildings
RouteResult CampusMap::route(
			     const std::string& from,
			     const std::string& to) {
  RouteResult result= {{}, 0, false};
  std::unordered_map<std::string, std::string> predecessors;
  auto distances =graph.dijkstra(from, predecessors);

  //check for missing or unreachable buildings
  if (distances.find(to) ==distances.end() ||
      distances.at(to) ==std::numeric_limits<int>::max()) {
    return result;
  }
  std::vector<std::string> reversedPath;
  std::string current=to;

  //follow the predecessors backwards to the starting building
  while (current != from) {
    reversedPath.push_back(current);
    if (predecessors.find(current) == predecessors.end()) {
      return result;
    }
    current = predecessors.at(current);
  }
  reversedPath.push_back(from);

  //store the path in the right travel order
  result.path.assign(reversedPath.rbegin(),
		     reversedPath.rend());
  result.totalDistance=distances.at(to);
  result.found=true;

  return result;
}


  
