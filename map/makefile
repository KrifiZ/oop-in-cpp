CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic -g

map: TestMap.cpp Map.h Employee.h Book.h
	$(CXX) $(CXXFLAGS) TestMap.cpp -o map

test: map
	./map

valgrind: map
	valgrind --leak-check=full --error-exitcode=1 ./map

clean:
	rm -f map

.PHONY: test valgrind clean
