#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "plt/plt.h"
#include "rng/rng.h"

#define SAMPLE_COUNT (1 << 20)


int main(void) {
    rng_seed(time(NULL), 1);

    float buffer[SAMPLE_COUNT];
    double mean = 0.0f;
    double mean_of_sqrs = 0.0f;

    for (size_t i = 0 ; i < SAMPLE_COUNT ; ++i) {
        buffer[i] = rng_norm();
        mean += buffer[i];
        mean_of_sqrs += buffer[i] * buffer[i];
    }

    mean /= SAMPLE_COUNT;
    mean_of_sqrs /= SAMPLE_COUNT;
    printf("mean: %.3f\n", mean);
    
    double var = mean_of_sqrs - (mean * mean);
    printf("variance: %.3f\n", var);

    plt_hist(buffer, SAMPLE_COUNT, 15, 46);

    return 0;
}
