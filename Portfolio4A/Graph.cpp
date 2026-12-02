#include "Graph.h"
#include <stdexcept>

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
