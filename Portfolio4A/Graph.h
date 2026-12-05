#ifndef GRAPH_H
#define GRAPH_H
#include <string>
#include <vector>
#include <unordered_map>

//represents a weighted edge to another vertex
struct Edge {
  std::string to;
  int weight;
};

class Graph {
 private:
  std::unordered_map<std::string, std::vector<Edge>> adjacency;

 public:
  void addVertex(const std::string& name);
  void addEdge(const std::string& a,
	       const std::string& b, int weight);
  std::vector<std::string> bfs(
			       const std::string& start) const;
  std::vector<std::string> dfs(
			       const std::string& start) const;
  std::unordered_map<std::string, int> dijkstra(
						const std::string& start) const;
  std::unordered_map<std::string, int> dijkstra(
						const std::string& start,
						std::unordered_map<std::string, std::string>& predecessors) const;
  
  bool isConnected() const;
};

#endif
