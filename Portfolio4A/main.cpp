#include "Graph.h"
#include <iostream>
#include <stdexcept>
#include "MergeSort.h"


//shows the traversal order
void printOrder(const std::vector<std::string>& order) {
  for (const std::string& vertex : order) {
    std::cout << vertex << " ";
  }
  std::cout << "\n";
}

int main() {
  Graph graph;
  graph.addVertex("A");
  graph.addVertex("B");
  graph.addVertex("C");
  graph.addVertex("D");
  graph.addVertex("E");
  graph.addEdge("A", "B", 2);
  graph.addEdge("A", "C", 4);
  graph.addEdge("B", "D", 3);
  graph.addEdge("B", "E", 5);
  graph.addEdge("C", "E", 1);

  std::cout << "--- Portfolio 4A Graph Tests ---\n";
  std::cout << "\nBFS from A\n";
  std::cout << "Expected: A B C D E\n";
  std::cout << "Actual:   ";
  printOrder(graph.bfs("A"));
  std::cout << "\nDFS from A\n";
  std::cout << "Expected: A B D E C\n";
  std::cout << "Actual:   ";
  printOrder(graph.dfs("A"));

  std::cout << "\nNegative Weight Test\n";

  try {
    graph.addEdge("A", "B", -1);
    std::cout << "FAIL: Negative weight accepted\n";
  } catch (const std::invalid_argument&) {
    std::cout << "PASS: negative weight rejected\n";
  }
  std::cout << "\nConnected Graph Test\n";
  std::cout << "Expected: true\n";
  std::cout << "Actual: "
	    << std::boolalpha
	    << graph.isConnected() << "\n";
  //add an isolated vertex to disconnect the graph
  graph.addVertex("F");
  std::cout << "\nDisconnected Graph Test\n";
  std::cout << "Expected: false\n";
  std::cout << "actual: "
	    << graph.isConnected() << "\n";
  graph.addEdge("E", "F", 2);
		std::cout << "\nReconnected Graph Test\n";
		std::cout << "expected: true\n";
		std::cout << "actual: "
			  << graph.isConnected() << "\n";
		std::cout << "\nDijkstra Shortest Distance Test\n";
		std::cout << "starting vertex: A\n";
		auto distances = graph.dijkstra("A");
		std::cout << "Vertex  Expected  Actual\n";
		std::cout << "A       0         " << distances.at("A") << "\n";
		std::cout << "B       2         " << distances.at("B") << "\n";
		std::cout << "C       4         " << distances.at("C") << "\n";
		std::cout << "D       5         " << distances.at("D") << "\n";
		std::cout << "E       5         " << distances.at("E") << "\n";
		std::cout << "F       7         " << distances.at("F") << "\n";
    
		std::cout << "\nMerge sort integer test\n";
		std::vector<int> numbers = {8, 3, 5, 1, 9, 2, 3};
		mergeSort(numbers);
		std::cout << "Expected: 1 2 3 3 5 8 9\n";
		std::cout << "Actual:   ";

		for (int number : numbers) {
		  std::cout << number << " ";
		}
		std::cout << "\n";
		std::cout << "\nMerge Sort String Test\n";
		std::vector<std::string> names = {
		  "David", "Charlie", "Alice", "Bob"
		};
		mergeSort(names);
		std::cout << "Expected: Alice Bob Charlie David\n";
		std::cout << "Actual:   ";
		printOrder(names);
  	  
  return 0;
}
