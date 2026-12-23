#ifndef RNG_H
#define RNG_H

#include <cstdint>
#include <random>

// Random number wrapper

// A cut-down version of the random number wrapper: only the functions
// this program needs. All names live in the namespace utils::rand.
namespace utils
{
  namespace rand
  {
    // Rng is an alias for our chosen random number engine (a Mersenne twister).
    using Rng = std::mt19937;

    // The engine itself; defined in rng.cpp.
    extern Rng rng;

    // Fix the seed, so that a run can be repeated exactly.
    void seedRand(uint_fast32_t seed);

    // A uniformly distributed double in [rangeBegin, rangeEnd).
    double randDouble(double rangeBegin, double rangeEnd);
  }
}

#endif
