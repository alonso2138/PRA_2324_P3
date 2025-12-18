CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iparte1 -Iparte2

all: bin/testBSTreeDict

bin/testBSTreeDict: testBSTreeDict.cpp BSTreeDict.h parte1/Dict.h parte1/TableEntry.h parte2/BSTree.h parte2/BSNode.h
	$(CXX) $(CXXFLAGS) -o bin/testBSTreeDict testBSTreeDict.cpp
	./bin/testBSTreeDict.exe

run: 
	g++ -o bin/a testBSTree.cpp BSTree.h
	./bin/a.exe
