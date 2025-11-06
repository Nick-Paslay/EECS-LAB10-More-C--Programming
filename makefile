CXX = g++//using g++ compiler
CXXFLAGS = -std=c++17 -Wall

all: main

main: main.o StringCalc.o //create executable from obkect file 
	$(CXX) $(CXXFLAGS) -o main main.o StringCalc.o

main.o: main.cpp StringCalc.h
	$(CXX) $(CXXFLAGS) -c main.cpp

StringCalc.o: StringCalc.cpp StringCalc.h
	$(CXX) $(CXXFLAGS) -c StringCalc.cpp

clean:
	rm -f *.o main
