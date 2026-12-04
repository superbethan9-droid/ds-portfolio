CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -g

all: main

main: main.cpp Graph.cpp Graph.h MinHeap.h MergeSort.h
	$(CXX) $(CXXFLAGS) main.cpp Graph.cpp -o main

run: main
	./main

clean:
	rm -f main *.o

.PHONY: all run clean
