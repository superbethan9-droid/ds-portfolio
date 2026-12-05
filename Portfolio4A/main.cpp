#include "Graph.h"
#include <iostream>
#include <stdexcept>
#include "MergeSort.h"
#include <limits>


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
		std::cout << "\n==== Final Edge Case tests ====\n";
		int failed=0;
		//shows whether each additional test is passed
		auto check=[&] (const std::string& name, bool passed) {
		  std::cout << name << ": "
			    << (passed ? "PASS" : "FAIL") << "\n";
		  if (!passed) {
		    ++failed;
		  }
		};
		Graph emptyGraph;
		check("empty graph connectivity",
		      emptyGraph.isConnected());
		check("Missing BFS starting vertex",
		      graph.bfs("Unknown").empty());

		check("Missing DFS starting vertex",
		      graph.dfs("Unknown").empty());
		check("Missing Dijkstra starting vertex",
		      graph.dijkstra("Unknown").empty());
		Graph testGraph;
		testGraph.addEdge("A", "B", 10);
		testGraph.addEdge("A", "C", 2);
		testGraph.addEdge("C", "B", 1);
		testGraph.addEdge("B", "D", 0);
		testGraph.addVertex("F");
		auto testDistances = testGraph.dijkstra("A");
		check("Alternative shortest path",
		      testDistances.at("B") ==3);
		check("zero weight edge",
		      testDistances.at("D") == 3);
		check("unreachable vertex",
		      testDistances.at("F") ==
		      std::numeric_limits<int>::max());
		check("undirected edge traversal",
		      testGraph.dijkstra("D").at("A") == 3);
		testGraph.addVertex("A");
		check("Duplicate vertex preserves edges",
		      testGraph.dijkstra("A").at("B") == 3);
		std::vector<int> empty;
		mergeSort(empty);
		check("Empty vector sorting", empty.empty());
		std::vector<int> single = {5};
		mergeSort(single);
		check("single element sorting",
		      single == std::vector<int>{5});
		std::vector<int> reversed = {5, 4, 3, 2, 1};
		mergeSort(reversed);
		check("reverse order sorting",
		      reversed == std::vector<int>{1, 2, 3, 4, 5});
		std::cout << "\nFailed edge case tests: "
			  << failed << "\n";
		if (failed != 0) {
		  return 1;
		}


  	  
  return 0;
}
