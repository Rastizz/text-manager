CXX=g++
CXXFLAGS=-std=c++17 -Wall
fm: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o fm
clean:
	rm -f fm