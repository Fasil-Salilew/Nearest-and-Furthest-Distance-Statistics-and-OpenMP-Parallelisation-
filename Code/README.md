# Nearest and Furthest

For each of N objects in the unit square, this program finds the distance to the **nearest**
and to the **furthest** other object, using the naive algorithm (every object is compared with
every other object). It supports two distance measures (standard/L2 and Manhattan/L1), serial
and OpenMP-parallel execution, and random or CSV-file input.

Everything below is run from inside the `Code` folder unless stated otherwise.

---

## 1. Quick start (no input files needed)

**Build** (requires a C++17 compiler with OpenMP, e.g. g++):

    make

If `make` is not available (e.g. plain Windows), use the equivalent command:

    g++ -std=c++17 -O2 -fopenmp -o nearest_furthest main.cpp rng.cpp io.cpp distance.cpp solver.cpp

**Run** (100,000 random locations, standard distance, serial):

    ./nearest_furthest -n 100000 -d std -s          (Linux / macOS / Git Bash)
    .\nearest_furthest.exe -n 100000 -d std -s      (Windows PowerShell)

The console then shows (the numbers and time will differ on your machine):

    Mean distance to nearest neighbour: 0.00158451
    Mean distance to furthest neighbour: 1.06909
    Time taken: 24.7711 seconds

and two files are written to the current folder: `nearest.csv` and `furthest.csv`.

Nothing needs to be edited, and no data files are required, to produce these results.

---

## 2. Command-line reference

Exactly one of `-n` / `-f` is required. The other flags are optional.

| Flag | Parameter | Meaning |
|------|-----------|---------|
| `-n` | number of locations | generate this many random locations (at least 2) |
| `-f` | file name | read locations from this CSV file instead |
| `-d` | `std` or `man` | standard (L2) or Manhattan (L1) distance. Default `std` |
| `-s` | none | run the serial code. This is the default if neither `-s` nor `-p` is given |
| `-p` | none | run the parallel (OpenMP) code |
| `-t` | threads | number of OpenMP threads (default: OpenMP's default, normally all cores) |
| `-sched` | `static` or `dynamic` | loop schedule for `-p` (default `static`) |
| `-chunk` | chunk size | chunk size for the schedule (default 0 = the schedule's default chunking) |
| `-seed` | integer | fix the random seed so that a random run can be repeated exactly |
| `-v` | none | after the run, also run the other version (serial/parallel) and check the results agree |

`-n` with `-f`, or `-s` with `-p`, is rejected with an error message. So are unknown flags,
missing values, non-numeric numbers, and a missing or badly formatted input file.

---

## 3. Using the supplied CSV files (`100000locations.csv`, `200000locations.csv`)

The data files are **not** part of the program and are not included in the submission. They are
only an input that you point the program at with `-f`.

1. Copy the two CSV files into the `Code` folder, next to the executable.
2. Run with `-f` instead of `-n`:

        ./nearest_furthest -f 100000locations.csv -d std -p
        ./nearest_furthest -f 100000locations.csv -d man -p
        ./nearest_furthest -f 200000locations.csv -d std -p

If the files are stored elsewhere, give the path instead, e.g. `-f ../data/100000locations.csv`.

The file format is one location per line, `x,y`, with both values between 0.0 and 1.0.
Windows line endings are accepted.

**Output files are overwritten on every run.** `nearest.csv` and `furthest.csv` always contain the
results of the most recent run. To keep results for both geometries, copy or rename them between runs.

---

## 4. How to do each task of the exercise

| Task | How |
|------|-----|
| Random locations | `-n 100000` |
| Locations from a CSV file | `-f 100000locations.csv` |
| Standard distance / Manhattan distance | `-d std` / `-d man` |
| Nearest and furthest distances for every object | automatic: written to `nearest.csv` and `furthest.csv`, one distance per line, in the order of the objects, with no header |
| Mean nearest and furthest distance, and run time | automatic: printed to the console |
| Serial run / parallel run | `-s` / `-p` |
| Check that the parallel code is correct | add `-v` (see below) |
| Effect of the number of threads | `-p -t 1`, `-p -t 2`, `-p -t 4`, ... |
| Effect of loop scheduling | `-p -sched static` or `-sched dynamic`, with `-chunk N` |
| Distribution graphs and timing graphs for the report | the two Python scripts in `Postprocessing` (section 5) |

**Checking correctness (`-v`).** With `-p -v` the program runs the parallel code, then also the
serial code, and compares every nearest and furthest distance and both means. It prints
`Verification passed` or `Verification FAILED`. The two can differ only by floating-point
rounding (the parallel mean adds the numbers in a different order), so a small tolerance
of 1e-12 is allowed.

    ./nearest_furthest -f 100000locations.csv -d man -p -t 4 -v
     ./nearest_furthest -f 100000locations.csv -d std -p -v

**Examples of timing experiments, done by hand:**

    ./nearest_furthest -f 100000locations.csv -d std -s
    ./nearest_furthest -f 100000locations.csv -d std -p -t 1
    ./nearest_furthest -f 100000locations.csv -d std -p -t 4
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8          # default static, chunk 0
    - Parallel run with loop scheduling schedule & chunk size sweep for comparison:
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched static -chunk 256
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched static  -chunk 64
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched static -chunk 1
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched dynamic -chunk 256
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched dynamic -chunk 64  
    ./nearest_furthest -f 100000locations.csv -d std -p -t 8 -sched dynamic -chunk 1
   

Timings vary from run to run, so repeat each one a few times and use the median.

---

## 5. Producing the graphs (the `Postprocessing` folder)

The graphs are not needed to compile or run the C++ program. The two Python scripts only read the
program's output and draw graphs. They need Python 3 with `numpy`, `pandas` and
`matplotlib`, and can be run from any folder. They read from the `data` folder inside
`Postprocessing` (already present) and write into a `figures` folder next to it.

**Distribution graphs.** Run the program once for each distance measure, from the `Code` folder.
The program always writes `nearest.csv` and `furthest.csv`, so copy them into
`Postprocessing/data` under new names after each run:

    ./nearest_furthest -f 100000locations.csv -d std -p
    cp nearest.csv  ../Postprocessing/data/nearest_std.csv
    cp furthest.csv ../Postprocessing/data/furthest_std.csv

    ./nearest_furthest -f 100000locations.csv -d man -p
    cp nearest.csv  ../Postprocessing/data/nearest_man.csv
    cp furthest.csv ../Postprocessing/data/furthest_man.csv

(On Windows PowerShell use `copy` in place of `cp`.) Then:

    python3 ../Postprocessing/plot_distributions.py

This writes `Postprocessing/figures/distributions.png`: histograms of the nearest and furthest
distances for both geometries. On the nearest-distance histograms it also draws the curve expected
for uniformly random points, and it prints the mean nearest distance next to the expected value
(0.5/sqrt(N) for L2, sqrt(pi/8)/sqrt(N) for L1).

**Timing graphs.** Record every timed run (the "Time taken" line printed by the program) as a line
in `Postprocessing/data/timings.csv`, with this header, and repeat each setting a few times:

    geometry,mode,threads,schedule,chunk,rep,seconds

Example of the format only (not real results):

    std,serial,1,none,0,1,12.4
    std,parallel,4,static,0,1,3.4
    std,parallel,4,dynamic,64,1,3.6

`mode` is `serial` or `parallel`; `threads` is the `-t` value (use 1 for serial runs); `schedule`
is `static` or `dynamic` (`none` for serial runs); `chunk` is the `-chunk` value (0 = default);
`rep` numbers the repeat. For the graphs, the data needs serial and parallel runs of both
geometries over several thread counts using the default static schedule, plus schedule and chunk
runs at the largest thread count. Then:

    python3 ../Postprocessing/plot_timings.py

This writes `Postprocessing/figures/timings.png` (speedup against number of threads, and a comparison of the
loop schedules using the median of the repeats) and prints the same numbers as a table, including
parallel efficiency (speedup divided by the number of threads).

(`python3` instead of `python` on Linux/macOS. The commands above are written for running from the
`Code` folder; from `Postprocessing` itself, just run `python plot_distributions.py`.) If a data file
is missing, the script stops and lists the files it expects.

---

## 6. Code structure

    main.cpp ......... reads the command line, loads the locations, times and runs the
    |                  chosen solver, writes the files, prints the results, optional -v check
    |
    +-- io.cpp ....... generateRandomPoints  (-n)   uses rng.cpp
    |                  readPointsCsv         (-f)
    |                  writeDistancesCsv     (nearest.csv, furthest.csv)
    |
    +-- solver.cpp ... solveSerial                        (-s)
    |                  solveParallel  --> solveParallelStatic / solveParallelDynamic   (-p)
    |                  findExtremes(i)  nearest and furthest distance for object i
    |                  resultsAgree     the comparison used by -v
    |
    +-- distance.cpp . standardDistance (L2), manhattanDistance (L1), calculateDistance
    +-- rng.cpp ...... seedRand, randDouble (Mersenne twister)
    +-- point.h ...... struct Point { double x, y; }

Data flow: **command line -> Options -> vector of Points -> Results (nearest, furthest, means)
-> nearest.csv, furthest.csv and the console.**

| File | Purpose |
|------|---------|
| `main.cpp` | command-line parsing, loading, timing, output, `-v` check |
| `solver.h/.cpp` | serial and parallel solvers, correctness comparison |
| `distance.h/.cpp` | the two distance measures |
| `io.h/.cpp` | random generation, CSV reading and writing |
| `rng.h/.cpp` | random number generation |
| `point.h` | the `Point` struct |
| `Makefile` | build instructions (`make`) |
| `../Postprocessing/plot_distributions.py` | histograms of the nearest and furthest distances |
| `../Postprocessing/plot_timings.py` | speedup and loop-schedule graphs |

---

## 7. Design decisions

- **Naive algorithm, as required.** For object `i`, `findExtremes` checks every other object `j != i`
  and keeps the smallest and largest distance.
- **Which loop is parallel.** The outer loop over `i` is parallelised. Each iteration reads the
  locations and writes only element `i` of the two result vectors, so iterations are independent and
  no locking is needed.
- **The means use a reduction.** Summing into one shared variable from many threads would be a race
  condition, so `reduction(+:sumNearest, sumFurthest)` gives each thread private partial sums that
  OpenMP adds together. The serial mean uses an ordinary loop.
- **Schedules.** Every iteration does the same amount of work (N-1 distance calculations), so
  `static` is expected to do well and `dynamic` to add scheduling overhead. The experiments test this.
  The static and dynamic solvers are separate functions with the same loop body.
- **Random numbers** are generated serially before the timed section, because the shared
  random number engine is not thread-safe.
- **Timing** covers the nearest/furthest calculation and the means, not loading the locations or
  writing the files.
- **Input checking.** Problems with user input (flags, files) give an error message and exit
  code 1. `assert` is used only for programmer errors, such as an invalid index.
- **Output precision** is the default C++ stream formatting, as the exercise specifies.
