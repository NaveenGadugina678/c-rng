#include "plt.h"

void plt_hist(float* data, size_t len, size_t rows, size_t cols) {
    // x-range
    float x_min = data[0], x_max = data[0];
    for (size_t i = 1 ; i < len ; ++i) {
        float val = data[i];

        if (x_min > val) x_min = val;
        if (x_max < val) x_max = val;
    }

    float x_range_inv = 1.0f / (x_max - x_min);

    // Keep track of bucket counts.
    size_t buckets[cols] = {};
    size_t bucket_max = 0;

    for (size_t i = 0; i < len; ++i) {
        size_t buc_ix = (data[i] - x_min) * x_range_inv * cols; // Normalizing
        buc_ix = buc_ix > cols - 1 ? cols - 1 : buc_ix;

        buckets[buc_ix]++;
        if (buckets[buc_ix] > bucket_max) {bucket_max = buckets[buc_ix];}
    }

    // PLOTTING

    char *blocks[] = {
        " ",
        "\u2581",
        "\u2582",
        "\u2583",
        "\u2584",
        "\u2585",
        "\u2586",
        "\u2587",
        "\u2588",
    };

    size_t sub_heights = sizeof(blocks) / sizeof(*blocks) - 1;

    // SCALING HEIGHTS
    for (size_t i = 0 ; i < cols ; ++i) {
        buckets[i] = (buckets[i] * rows * sub_heights) / bucket_max;
    }

    for (size_t row = 0 ; row < rows; ++row) {
        size_t height = (rows - 1 - row) * sub_heights;
        for (size_t col = 0 ; col < cols ; ++col) {
            int block_ix = buckets[col] - height;

            block_ix = block_ix < 0 ? 0 : block_ix;
            block_ix = block_ix > (int) sub_heights ? sub_heights : block_ix;

            printf("%s", blocks[block_ix]);
        }
        printf("\n");
    }
}


