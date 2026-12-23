#ifndef DISTANCE_H
#define DISTANCE_H

#include "point.h"


// The two ways of measuring the distance between two objects.
enum class DistanceType
{
    Standard,   // L2 norm: straight-line distance
    Manhattan   // L1 norm: only horizontal and vertical movement
};

// Straight-line (L2) distance between a and b.
double standardDistance(const Point& a, const Point& b);

// Taxicab (L1) distance between a and b.
double manhattanDistance(const Point& a, const Point& b);

// Distance between a and b using the requested measure.
double calculateDistance(const Point& a, const Point& b, DistanceType type);

#endif
