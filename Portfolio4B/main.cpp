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

  return 0;
}
    
