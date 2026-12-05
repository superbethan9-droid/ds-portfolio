#ifndef CAMPUSMAP_H
#define CAMPUSMAP_H
#include "Graph.h"
#include <string>
#include <vector>

//stores the result of a shortest path search
struct RouteResult {
  std::vector<std::string> path;
  int totalDistance;
  bool found;
};
class CampusMap {
private:
  Graph graph;
  
public:
  void loadFromFile(const std::string& filename);
  RouteResult route(const std::string& from,
		    const std::string& to);
  std::vector<std::string> reachable(
				     const std::string& from) const;
  bool isFullyConnected() const;
  std::vector<std::string> nearest(
				   const std::string& from, int k) const;
};


#endif
