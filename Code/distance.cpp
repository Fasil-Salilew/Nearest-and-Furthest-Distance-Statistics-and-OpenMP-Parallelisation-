#include <cmath>
#include "distance.h"

// Distance norm(x, y) = sqrt(x*x + y*y)
double standardDistance(const Point& a, const Point& b)
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

double manhattanDistance(const Point& a, const Point& b)
{
    return std::fabs(a.x - b.x) + std::fabs(a.y - b.y);
}

double calculateDistance(const Point& a, const Point& b, DistanceType type)
{
    if (type == DistanceType::Manhattan)
    {
        return manhattanDistance(a, b);
    }
    return standardDistance(a, b);
}
