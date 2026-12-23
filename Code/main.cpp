// Nearest and Furthest: for each of N objects in the unit square, find the
// distance to the nearest and to the furthest other object (naive O(N^2)
// algorithm, in serial or in parallel with OpenMP.

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <omp.h>

#include "distance.h"
#include "io.h"
#include "point.h"
#include "rng.h"
#include "solver.h"

// All settings that can be given on the command line.
struct Options
{
    int numPoints = 0;                           // -n : number of random locations
    std::string inputFile;                       // -f : CSV file of locations
    DistanceType distanceType = DistanceType::Standard;   // -d : std or man
    bool parallel = false;                       // -p (true) or -s (false)
    int numThreads = 0;                          // -t : 0 means "OpenMP default"
    Schedule schedule = Schedule::Static;        // -sched : static or dynamic
    int chunkSize = 0;                           // -chunk : 0 means "default chunking"
    bool verify = false;                         // -v : cross-check serial against parallel
    bool haveSeed = false;                       // -seed given?
    int seed = 0;
};

void printUsage()
{
    using std::cerr;
    using std::endl;

    cerr << "Usage: nearest_furthest (-n <numLocations> | -f <file.csv>) [-d std|man] [-s | -p]\n"
         << "  -n  number of random locations to generate (at least 2)\n"
         << "  -f  CSV file of locations, one 'x,y' pair per line\n"
         << "  -d  distance type: std (standard, default) or man (Manhattan)\n"
         << "  -s  run the serial code (default)\n"
         << "  -p  run the parallel (OpenMP) code\n"
         << "Optional:\n"
         << "  -t <threads>      number of OpenMP threads\n"
         << "  -sched <type>     loop schedule for -p: static (default) or dynamic\n"
         << "  -chunk <size>     chunk size for the schedule (0 = default)\n"
         << "  -seed <integer>   fix the random seed, for repeatable runs\n"
         << "  -v                also run the other (serial/parallel) code and check the results agree\n";
}

// Convert text to a whole number. Returns false unless the whole text is an integer.
bool parseInt(const std::string& text, int& value)
{
    std::istringstream in(text);
    char extra;
    return (in >> value) && !(in >> extra);
}

// Read the command line into 'options'. Returns false (after printing a
// message) if it is invalid. This is user input, so invalid values are
// reported with if statements rather than assert.
// plain string comparisons used.

bool parseArguments(int argc, char* argv[], Options& options)
{
    using std::cerr;
    using std::endl;
    using std::string;

    bool haveN = false;
    bool haveF = false;
    bool haveS = false;
    bool haveP = false;

    for (int i = 1; i < argc; ++i)
    {
        const string flag = argv[i];

        if (flag == "-s")
        {
            haveS = true;
        }
        else if (flag == "-p")
        {
            haveP = true;
        }
        else if (flag == "-v")
        {
            options.verify = true;
        }
        else if (flag == "-n" || flag == "-f" || flag == "-d" || flag == "-t" ||
                 flag == "-sched" || flag == "-chunk" || flag == "-seed")
        {
            // These flags are followed by a value.
            if (i + 1 >= argc)
            {
                cerr << "Error: flag " << flag << " needs a value" << endl;
                return false;
            }
            const string value = argv[++i];

            if (flag == "-n")
            {
                haveN = true;
                if (!parseInt(value, options.numPoints) || options.numPoints < 2)
                {
                    cerr << "Error: -n needs a whole number of at least 2" << endl;
                    return false;
                }
            }
            else if (flag == "-f")
            {
                haveF = true;
                options.inputFile = value;
            }
            else if (flag == "-d")
            {
                if (value == "std")
                {
                    options.distanceType = DistanceType::Standard;
                }
                else if (value == "man")
                {
                    options.distanceType = DistanceType::Manhattan;
                }
                else
                {
                    cerr << "Error: -d must be std or man" << endl;
                    return false;
                }
            }
            else if (flag == "-t")
            {
                if (!parseInt(value, options.numThreads) || options.numThreads < 1)
                {
                    cerr << "Error: -t needs a whole number of at least 1" << endl;
                    return false;
                }
            }
            else if (flag == "-sched")
            {
                if (value == "static")
                {
                    options.schedule = Schedule::Static;
                }
                else if (value == "dynamic")
                {
                    options.schedule = Schedule::Dynamic;
                }
                else
                {
                    cerr << "Error: -sched must be static or dynamic" << endl;
                    return false;
                }
            }
            else if (flag == "-chunk")
            {
                if (!parseInt(value, options.chunkSize) || options.chunkSize < 0)
                {
                    cerr << "Error: -chunk needs a whole number of at least 0" << endl;
                    return false;
                }
            }
            else   // -seed
            {
                options.haveSeed = true;
                if (!parseInt(value, options.seed) || options.seed < 0)
                {
                    cerr << "Error: -seed needs a non-negative whole number" << endl;
                    return false;
                }
            }
        }
        else
        {
            cerr << "Error: unknown flag " << flag << endl;
            return false;
        }
    }

    // Exactly one source of locations, and not both serial and parallel.
    if (haveN == haveF)
    {
        cerr << "Error: give exactly one of -n and -f" << endl;
        return false;
    }
    if (haveS && haveP)
    {
        cerr << "Error: give at most one of -s and -p" << endl;
        return false;
    }
    options.parallel = haveP;
    return true;
}

// Fill 'points' from a file or by random generation, as required.
bool loadPoints(const Options& options, std::vector<Point>& points)
{
    using std::cerr;
    using std::endl;

    if (!options.inputFile.empty())
    {
        // What if the file does not exist
        std::ifstream in(options.inputFile);
        if (!in)
        {
            cerr << "Error: cannot open input file " << options.inputFile << endl;
            return false;
        }
        if (!readPointsCsv(in, points))
        {
            return false;
        }
        if (points.size() < 2)
        {
            cerr << "Error: the input file must contain at least 2 locations" << endl;
            return false;
        }
    }
    else
    {
        generateRandomPoints(options.numPoints, points);
    }
    return true;
}

// Write one of the two output files. Returns false if it cannot be written.
bool writeDistanceFile(const std::string& fileName, const std::vector<double>& distances)
{
    std::ofstream out(fileName);
    if (!out)
    {
        std::cerr << "Error: cannot write to " << fileName << std::endl;
        return false;
    }
    writeDistancesCsv(out, distances);
    return true;
}

// Run the serial code (runParallel false) or the parallel code (true).
Results runSolver(const std::vector<Point>& points, const Options& options, bool runParallel)
{
    if (runParallel)
    {
        return solveParallel(points, options.distanceType, options.schedule, options.chunkSize);
    }
    return solveSerial(points, options.distanceType);
}

int main(int argc, char* argv[])
{
    using std::cout;
    using std::endl;

    Options options;
    if (!parseArguments(argc, argv, options))
    {
        printUsage();
        return EXIT_FAILURE;
    }

    if (options.haveSeed)
    {
        utils::rand::seedRand(static_cast<uint_fast32_t>(options.seed));
    }
    if (options.numThreads > 0)
    {
        // omp_set_num_threads
        omp_set_num_threads(options.numThreads);
    }

    std::vector<Point> points;
    if (!loadPoints(options, points))
    {
        return EXIT_FAILURE;
    }

    // Time only the calculation (not the loading or the file output).
    // with omp_get_wtime
    const double startTime = omp_get_wtime();
    const Results results = runSolver(points, options, options.parallel);
    const double timeTaken = omp_get_wtime() - startTime;

    if (!writeDistanceFile("nearest.csv", results.nearest) ||
        !writeDistanceFile("furthest.csv", results.furthest))
    {
        return EXIT_FAILURE;
    }

    cout << "Mean distance to nearest neighbour: " << results.meanNearest << endl;
    cout << "Mean distance to furthest neighbour: " << results.meanFurthest << endl;
    cout << "Time taken: " << timeTaken << " seconds" << endl;

    // run the other version (serial <-> parallel) and compare.
    if (options.verify)
    {
        const Results check = runSolver(points, options, !options.parallel);
        if (resultsAgree(results, check))
        {
            cout << "Verification passed: serial and parallel results agree." << endl;
        }
        else
        {
            cout << "Verification FAILED: serial and parallel results differ." << endl;
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
