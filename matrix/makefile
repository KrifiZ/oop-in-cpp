CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic -g

matrix: TestMatrix.cpp Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) TestMatrix.cpp Matrix.cpp -o matrix

test: matrix
	./matrix

valgrind: matrix
	valgrind --leak-check=full --error-exitcode=1 ./matrix

clean:
	rm -f matrix matrix_ok.txt matrix_bad.txt

.PHONY: test valgrind clean
