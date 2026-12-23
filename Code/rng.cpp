#include <cassert>
#include "rng.h"

// Random number wrapper

namespace utils
{
  namespace rand
  {
    // Seeded from std::random_device, so each run differs unless seedRand is called.
    Rng rng(static_cast<unsigned>(std::random_device()()));

    void seedRand(uint_fast32_t seed)
    {
      rng.seed(seed);
    }

    double randDouble(double rangeBegin, double rangeEnd)
    {
      // An empty range would be a programming error.
      assert(rangeEnd > rangeBegin);
      std::uniform_real_distribution<> dist {rangeBegin, rangeEnd};
      return dist(rng);
    }
  }
}
