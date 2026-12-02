#include "rng.h"
#include <stdint.h>
#include <stdlib.h>

// *Really* minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apache License 2.0 (NO WARRANTY, etc. see website)
#define PCG32_INITIALIZER   { 0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL }
pcg32_random_t pcg32_global = PCG32_INITIALIZER;

// seed
void pcg32_srandom_r(pcg32_random_t* rng, uint64_t initstate, uint64_t initseq)
{
    rng->state = 0U;
    rng->inc = (initseq << 1u) | 1u;
    pcg32_random_r(rng);
    rng->state += initstate;
    pcg32_random_r(rng);
}

void rng_seed(uint64_t seed, uint64_t seq)
{
    pcg32_srandom_r(&pcg32_global, seed, seq);
}

// float random number generator
static float uint32_max_inv = 1.0f / ((float)UINT32_MAX + 1.0f);
float rng_f(void) { return pcg32_random_r(&pcg32_global) * uint32_max_inv; }

float rng_norm(void) {
#define ROUNDS 12
    float sum = -0.5f * ROUNDS;
    for (size_t i = 0 ; i < ROUNDS ; ++i) {
        sum += rng_f();
    }

    return sum;
}
