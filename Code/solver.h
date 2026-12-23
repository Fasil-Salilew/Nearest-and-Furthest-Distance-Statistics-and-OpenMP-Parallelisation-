#ifndef SOLVER_H
#define SOLVER_H

#include <vector>
#include "distance.h"
#include "point.h"

// Everything the solvers produce.
struct Results
{
    std::vector<double> nearest;    // nearest[i]  = distance from object i to its nearest other object
    std::vector<double> furthest;   // furthest[i] = distance from object i to its furthest other object
    double meanNearest;
    double meanFurthest;
};

// OpenMP loop schedules that can be compared.
enum class Schedule
{
    Static,
    Dynamic
};

// For object i, find the distances to the nearest and furthest other objects
// by checking every other object in turn (the naive O(N) search per object)
void findExtremes(int i, const std::vector<Point>& points, DistanceType type,
                  double& nearest, double& furthest);

// Serial solver.
Results solveSerial(const std::vector<Point>& points, DistanceType type);

// Parallel solver using OpenMP. chunkSize == 0 means "use the schedule's default chunking".
Results solveParallelStatic(const std::vector<Point>& points, DistanceType type, int chunkSize);
Results solveParallelDynamic(const std::vector<Point>& points, DistanceType type, int chunkSize);

// Calls the parallel solver that matches the requested schedule.
Results solveParallel(const std::vector<Point>& points, DistanceType type,
                      Schedule schedule, int chunkSize);

// True if two sets of results agree to within floating-point rounding.
bool resultsAgree(const Results& a, const Results& b);

#endif
