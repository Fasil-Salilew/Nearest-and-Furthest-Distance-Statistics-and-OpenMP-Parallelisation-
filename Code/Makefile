# Build with:  make          (produces ./nearest_furthest)
# Without make, the equivalent command is:
#   g++ -std=c++17 -O2 -Wall -Wextra -fopenmp -o nearest_furthest main.cpp rng.cpp io.cpp distance.cpp solver.cpp

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -fopenmp
SOURCES  = main.cpp rng.cpp io.cpp distance.cpp solver.cpp
HEADERS  = point.h rng.h io.h distance.h solver.h

nearest_furthest: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f nearest_furthest nearest_furthest.exe
