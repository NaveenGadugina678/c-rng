#ifndef RNG_H
#define RNG_H

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t state;  uint64_t inc; } pcg32_random_t;

extern pcg32_random_t pcg32_global;

inline uint32_t pcg32_random_r(pcg32_random_t* rng)
{
    uint64_t oldstate = rng->state;
    // Advance internal state
    rng->state = oldstate * 6364136223846793005ULL + (rng->inc|1);
    // Calculate output function (XSH RR), uses old state for max ILP
    uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
    uint32_t rot = oldstate >> 59u;
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

// unsigned integer random number generator
inline uint32_t rng_u(void) { return pcg32_random_r(&pcg32_global); }

 
float rng_f(void);
float rng_norm(void);
void rng_seed(uint64_t seed, uint64_t seq);

#endif // RNG_H
