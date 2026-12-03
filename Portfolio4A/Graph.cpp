#include "Graph.h"
#include <stdexcept>
#include <queue>
#include <unordered_set>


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
