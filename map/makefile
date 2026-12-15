CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic -g

map: TestMap.o Employee.o Book.o
	$(CXX) $(CXXFLAGS) TestMap.o Employee.o Book.o -o map

TestMap.o: TestMap.cpp Map.h Employee.h Book.h
	$(CXX) $(CXXFLAGS) -c TestMap.cpp

Employee.o: Employee.cpp Employee.h
	$(CXX) $(CXXFLAGS) -c Employee.cpp

Book.o: Book.cpp Book.h
	$(CXX) $(CXXFLAGS) -c Book.cpp

test: map
	./map

valgrind: map
	valgrind --leak-check=full --error-exitcode=1 ./map

clean:
	rm -f map *.o

.PHONY: test valgrind clean
