This portfolio uses a weighted, undirected graph using a adjacency list, it includes breadth first search, depth first seach, Dijkstra shortest path algorithm, a graph connectivity check, and a merge sort algorithm.

Graph.cpp - the graph algorithms
MinHeap.h - same on from Portfolio3a
MergeSort.h - template based merge sort
main.cpp - tests showing the function of the graph and sorting algos
MakeFile - compile, excecute, and cleanup commands
REFLECTION.md - reflection on the process

Negative edge weights are rejected with an exception, unreachable vertices in the Dijkstra algorithm are represented by INT_MAX. Distances greater than or equal to INT_MAX produce an overflow exception. Empty graphs are treated as connected, and missing starting vertices return empty traversal or distance results.

make - compile the program
make run - excecute the procram
make clean - removes the compiled files

