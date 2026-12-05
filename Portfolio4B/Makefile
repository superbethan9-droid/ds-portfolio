CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -g
PARTA = ../Portfolio4A

all: main

main: main.cpp CampusMap.cpp CampusMap.h $(PARTA)/Graph.cpp $(PARTA)/Graph.h $(PARTA)/MinHeap.h $(PARTA)/MergeSort.h
	$(CXX) $(CXXFLAGS) -I$(PARTA) main.cpp CampusMap.cpp $(PARTA)/Graph.cpp -o main

run: main
	./main

clean:
	rm -f main *.o

.PHONY: all run clean
