#include <cassert>
#include <cmath>
#include "solver.h"

// Functions as small and independently testable units
void findExtremes(int i, const std::vector<Point>& points, DistanceType type,
                  double& nearest, double& furthest)
{
    const int n = static_cast<int>(points.size());

    // Defensive checks: there must be another object, and i must be a valid index.
    assert(n >= 2);
    assert(i >= 0 && i < n);

    // Start from the first object that is not i, so nearest/furthest hold real distances.
    const int first = (i == 0) ? 1 : 0;
    nearest = calculateDistance(points[i], points[first], type);
    furthest = nearest;

    for (int j = 0; j < n; ++j)
    {
        if (j != i)
        {
            const double d = calculateDistance(points[i], points[j], type);
            if (d < nearest)
            {
                nearest = d;
            }
            if (d > furthest)
            {
                furthest = d;
            }
        }
    }
}

// Serial mean calculation.
static void computeMeansSerial(Results& results)
{
    const int n = static_cast<int>(results.nearest.size());
    double sumNearest = 0.0;
    double sumFurthest = 0.0;
    for (int i = 0; i < n; ++i)
    {
        sumNearest += results.nearest[i];
        sumFurthest += results.furthest[i];
    }
    results.meanNearest = sumNearest / n;
    results.meanFurthest = sumFurthest / n;
}

// Loop parallelisation options: Reductions
// Parallel mean calculation. Every thread would otherwise update the same two
// sums at once, so we use a reduction: each thread keeps
// private partial sums, which OpenMP adds together at the end of the loop.

static void computeMeansParallel(Results& results)
{
    const int n = static_cast<int>(results.nearest.size());
    double sumNearest = 0.0;
    double sumFurthest = 0.0;
    #pragma omp parallel for reduction(+:sumNearest, sumFurthest)
    for (int i = 0; i < n; ++i)
    {
        sumNearest += results.nearest[i];
        sumFurthest += results.furthest[i];
    }
    results.meanNearest = sumNearest / n;
    results.meanFurthest = sumFurthest / n;
}

Results solveSerial(const std::vector<Point>& points, DistanceType type)
{
    const int n = static_cast<int>(points.size());
    Results results;
    results.nearest.resize(n);
    results.furthest.resize(n);

    for (int i = 0; i < n; ++i)
    {
        findExtremes(i, points, type, results.nearest[i], results.furthest[i]);
    }
    computeMeansSerial(results);
    return results;
}

// Parallel for loops
// Each iteration of the i loop reads only 'points' and writes only element i of
// the two result vectors, so the iterations are independent and need neither a
// reduction nor a critical section. The loop body is the same in all the
// parallel solvers; only the schedule clause differs.

Results solveParallelStatic(const std::vector<Point>& points, DistanceType type, int chunkSize)
{
    const int n = static_cast<int>(points.size());
    Results results;
    results.nearest.resize(n);
    results.furthest.resize(n);

    //  Loop parallelisation options: Schedules (static)
    if (chunkSize > 0)
    {
        #pragma omp parallel for schedule(static, chunkSize)
        for (int i = 0; i < n; ++i)
        {
            findExtremes(i, points, type, results.nearest[i], results.furthest[i]);
        }
    }
    else
    {
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < n; ++i)
        {
            findExtremes(i, points, type, results.nearest[i], results.furthest[i]);
        }
    }
    computeMeansParallel(results);
    return results;
}

Results solveParallelDynamic(const std::vector<Point>& points, DistanceType type, int chunkSize)
{
    const int n = static_cast<int>(points.size());
    Results results;
    results.nearest.resize(n);
    results.furthest.resize(n);

    // Dynamic schedules
    if (chunkSize > 0)
    {
        #pragma omp parallel for schedule(dynamic, chunkSize)
        for (int i = 0; i < n; ++i)
        {
            findExtremes(i, points, type, results.nearest[i], results.furthest[i]);
        }
    }
    else
    {
        #pragma omp parallel for schedule(dynamic)
        for (int i = 0; i < n; ++i)
        {
            findExtremes(i, points, type, results.nearest[i], results.furthest[i]);
        }
    }
    computeMeansParallel(results);
    return results;
}

Results solveParallel(const std::vector<Point>& points, DistanceType type,
                      Schedule schedule, int chunkSize)
{
    if (schedule == Schedule::Dynamic)
    {
        return solveParallelDynamic(points, type, chunkSize);
    }
    return solveParallelStatic(points, type, chunkSize);
}

// The parallel mean sums in a different order from the serial one, so the
// means can differ in the last few digits. The per-object distances are
// computed by the same code, but are compared with a tolerance .
bool resultsAgree(const Results& a, const Results& b)
{
    const double tolerance = 1.0e-12;

    if (a.nearest.size() != b.nearest.size() || a.furthest.size() != b.furthest.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.nearest.size(); ++i)
    {
        if (std::fabs(a.nearest[i] - b.nearest[i]) > tolerance ||
            std::fabs(a.furthest[i] - b.furthest[i]) > tolerance)
        {
            return false;
        }
    }
    return std::fabs(a.meanNearest - b.meanNearest) <= tolerance &&
           std::fabs(a.meanFurthest - b.meanFurthest) <= tolerance;
}
