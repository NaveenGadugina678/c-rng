#ifndef RNG_H
#define RNG_H

uint32_t rng_u(void);
float rng_f(void);
float rng_norm(void);
void rng_seed(uint64_t seed, uint64_t seq);

#endif // RNG_H
