#include <iostream>
#include <sstream>
#include <string>
#include "io.h"
#include "rng.h"

void generateRandomPoints(int numPoints, std::vector<Point>& points)
{
    using utils::rand::randDouble;

    points.clear();
    points.reserve(numPoints);   // avoids repeated reallocation while filling
    for (int i = 0; i < numPoints; ++i)
    {
        // Generated serially: the random number engine is shared and not thread-safe.
        const double x = randDouble(0.0, 1.0);
        const double y = randDouble(0.0, 1.0);
        points.push_back({x, y});
    }
}

// Input from a CSV file 
bool readPointsCsv(std::istream& in, std::vector<Point>& points)
{
    using std::cerr;
    using std::endl;

    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line))
    {
        ++lineNumber;

        // Tolerate Windows line endings.
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        std::istringstream lineIn(line);
        double x, y;
        char comma;
        if (!(lineIn >> x >> comma >> y) || comma != ',')
        {
            cerr << "Error: line " << lineNumber
                 << " of the input file is not of the form x,y" << endl;
            return false;
        }
        points.push_back({x, y});
    }
    return true;
}

// Output to CSV files
void writeDistancesCsv(std::ostream& out, const std::vector<double>& distances)
{
    for (double d : distances)
    {
        out << d << '\n';
    }
}
