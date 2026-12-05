#include "Graph.h"
#include <stdexcept>
#include <queue>
#include <unordered_set>
#include "MinHeap.h"
#include <limits>
#include <utility>


//adds a vertex without overwriting the existing edges
void Graph::addVertex(const std::string& name) {
  adjacency.try_emplace(name);
}

//adds a weighted undirected edge between two vertices
void Graph::addEdge(const std::string& a,
		    const std::string& b, int weight) {

  // Dijkstras algotothm requires non negative weights
  if (weight < 0) {
    throw std::invalid_argument(
				"Edge weight can't be negative");
  }
  addVertex(a);
  addVertex(b);

  //store the edge in both directions
  adjacency[a].push_back({b, weight});
  adjacency[b].push_back({a, weight});
}


//visits vertices level by level using a queue
std::vector<std::string> Graph::bfs(
				    const std::string& start) const {
  std::vector<std::string> order;
  std::unordered_set<std::string> visited;
  std::queue<std::string> pending;

  if (adjacency.find(start) == adjacency.end()) {
    return order;
  }
  visited.insert(start);
  pending.push(start);
  while (!pending.empty()){
    std::string current = pending.front();
    pending.pop();
    order.push_back(current);
    for (const Edge& edge : adjacency.at(current)) {
      if (visited.find(edge.to) == visited.end()) {
	visited.insert(edge.to);
	pending.push(edge.to);
      }
    }
  }
  return order;
}

//explores each branch before backtracking.
std::vector<std::string> Graph::dfs(
				    const std::string& start) const {

  std::vector<std::string> order;
  std::unordered_set<std::string> visited;
  std::vector<std::string> pending;
  if (adjacency.find(start) == adjacency.end()) {
    return order;
  }
  pending.push_back(start);
  while (!pending.empty()) {
    std::string current = pending.back();
    pending.pop_back();

    if (visited.find(current) != visited.end()) {
      continue;
    }
    visited.insert(current);
    order.push_back(current);
    const auto& neighbors = adjacency.at(current);

    // Reverse insertion preserves neighbor visitation order.
    for (auto it = neighbors.rbegin();
	 it != neighbors.rend(); ++it) {
      if (visited.find(it->to) == visited.end()) {
	pending.push_back(it->to);
      }
    }
  }
  return order;
}
    
//checks if every vertex is reachable from 1 starting vertex or not
bool Graph::isConnected() const {
  if (adjacency.empty()) {
    return true;
  }
  std::string start = adjacency.begin()->first;
  return bfs(start).size() == adjacency.size();
}

//finds the shortest distance form the start to every vertex
std::unordered_map<std::string, int> Graph::dijkstra(
						     const std::string& start) const {
  std::unordered_map<std::string, std::string> predecessors;
  return dijkstra(start, predecessors);
}
//calculates the shortest distances and tracks the predecessors
std::unordered_map<std::string, int> Graph::dijkstra(
						     const std::string& start,
						     std::unordered_map<std::string, std::string>& predecessors) const {
  predecessors.clear();
    
  std::unordered_map<std::string, int> distances;
  std::unordered_map<std::string, long long> best;
  const int INF=std::numeric_limits<int>::max();

  //return a empty map if the starting vertex doesn exist
  if (adjacency.find(start) ==adjacency.end()) {
    return distances;
  }
  //initialize all vertices as unreachable
  for (const auto& vertex : adjacency) {
    distances[vertex.first]=INF;
  }
  //store distance first so that the heap prioritizes smaller distances
  MinHeap<std::pair<long long, std::string>> pending;
  best[start] = 0;
  pending.insert({0, start});
  while (!pending.isEmpty()) {
    auto current=pending.extractMin();
    long long currentDistance=current.first;
    std::string currentVertex=current.second;

    //ignore the outdated heap entries
    if (currentDistance !=best.at(currentVertex)) {
      continue;
    }
    //check if each neighboring vertex has a shorter path
    for (const Edge& edge : adjacency.at(currentVertex)) {
      long long newDistance = currentDistance + edge.weight;
      if (best.find(edge.to) == best.end() ||
        newDistance < best.at(edge.to)) {
        best[edge.to] = newDistance;
	//remembers the previous vertex on the shortest path
	predecessors[edge.to]=currentVertex;
	
        pending.insert({newDistance, edge.to});
      }
    }
  }
  //convert distances to the required integer return type
  for (const auto& vertex : best) {
    if (vertex.second >=INF) {
      throw std::overflow_error("distance is too large");
    }
    distances[vertex.first] =
      static_cast<int>(vertex.second);
  }
  return distances;
}
