#include "CampusMap.h"
#include <iostream>
#include <exception>


int main() {
  CampusMap campus;
  try {
    campus.loadFromFile("campus.txt");
  } catch (const std::exception& error) {
    std::cerr << error.what() << "\n";
    return 1;
  }
  std::cout << "==== campus navigation system ====\n";
  std::cout << "campus map loaded successfully\n";
  auto buildings = campus.reachable("Library");
  std::cout << "\nReachable Buildings Test\n";
  std::cout << "Starting building: Library\n";
  std::cout << "Expected count: 10\n";
  std::cout << "Actual count:   "
            << buildings.size() << "\n";
  std::cout << "\nReachable buildings:\n";

  for (const std::string& name : buildings) {
    std::cout << name << "\n";
  }
  std::cout << "\nCampus connectivity test\n";
  std::cout << "expected: true\n";
  std::cout << "Actual:  "
	    << std::boolalpha
	    << campus.isFullyConnected() << "\n";
  std::cout << "\nShortest Route Test\n";
  std::cout << "From: Library\n";
  std::cout << "To: DormB\n";

  RouteResult result = campus.route("Library", "DormB");

  if (result.found) {
    std::cout << "Expected: Library -> StudentCenter"
              << " -> Dining -> DormB\n";

    std::cout << "Actual:   ";
    for (std::size_t i = 0; i < result.path.size(); ++i) {
      if (i > 0) {
        std::cout << " -> ";
      }
      std::cout << result.path[i];
    }
    std::cout << "\n";
    std::cout << "Expected time: 8 minutes\n";
    std::cout << "Actual time:   "
              << result.totalDistance << " minutes\n";
  } else {
    std::cout << "No path found.\n";
  }

  std::cout << "\nSame Building Test\n";
  result = campus.route("Library", "Library");
  std::cout << "Expected distance: 0\n";
  std::cout << "Actual distance:   "
            << result.totalDistance << "\n";

  std::cout << "Route found: "
            << std::boolalpha << result.found << "\n";
  std::cout << "\nInvalid Building Test\n";
  result = campus.route("Library", "Unknown");
  std::cout << "Expected: false\n";
  std::cout << "Actual:   "
	    << result.found << "\n";

  std::cout << "\nNearest Buildings Test\n";
  std::cout << "Starting building: Library\n";
  std::cout << "Number requested: 4\n";
  auto closest = campus.nearest("Library", 4);

  std::cout << "Expected: StudentCenter Admin Dining Science\n";
  std::cout << "Actual:   ";
  for (const std::string& name : closest) {
    std::cout << name << " ";
  }
  std::cout << "\n";
  std::cout << "\nNearest Large k Test\n";
  std::cout << "Expected count: 9\n";
  std::cout << "Actual count:   "
            << campus.nearest("Library", 20).size() << "\n";

  std::cout << "\nNearest Zero k Test\n";
  std::cout << "Expected count: 0\n";
  std::cout << "Actual count:   "
            << campus.nearest("Library", 0).size() << "\n";
  std::cout << "\nNearest Invalid Building Test\n";
  std::cout << "Expected count: 0\n";
  std::cout << "Actual count:   "
            << campus.nearest("Unknown", 4).size() << "\n";

  return 0;
}
    
