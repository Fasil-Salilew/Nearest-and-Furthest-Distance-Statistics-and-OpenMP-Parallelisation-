#ifndef IO_H
#define IO_H

#include <istream>
#include <ostream>
#include <vector>
#include "point.h"

// Fill 'points' with numPoints random locations in the unit square.
void generateRandomPoints(int numPoints, std::vector<Point>& points);

// Read locations from a CSV stream, one "x,y" pair per line.
// Returns false if a line is badly formatted.
bool readPointsCsv(std::istream& in, std::vector<Point>& points);

// Write one distance per line, with no header and default formatting.
void writeDistancesCsv(std::ostream& out, const std::vector<double>& distances);

#endif
