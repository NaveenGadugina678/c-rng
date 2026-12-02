# c-rng

A lightweight, zero-dependency C pseudorandom number generator library built around minimal **PCG32**, bundled with a Unicode terminal histogram plotter and a binary PPM (`P6`) noise-image benchmark.

## Features

- **Minimal PCG32 Engine**: Implements `pcg32_random_r` (XSH RR output function) with 64-bit state and configurable stream sequences.
- **Distribution Helpers**: Uniform 32-bit unsigned integers (`rng_u`), uniform floats in `[0, 1)` (`rng_f`), and an Irwin–Hall standard normal approximation (`rng_norm`, summing 12 uniform samples).
- **Terminal Histogram Plotter**: Renders binned floating-point distributions directly in the terminal using Unicode eighth-block characters (`▁`–`█`).
- **PPM Image Generator & Stress Test**: Generates a `960 × 540` RGB binary PPM (`P6`) image (`image.ppm`) over `67,108,864` (`1 << 26`) iterations for visual inspection and throughput benchmarking.
- **Zero Runtime Dependencies**: Pure C built with `cc -Wall -Wextra -O3` and a self-discovering `Makefile`.

## Project Structure

```text
c-rng/
├── Makefile
├── image.ppm           # Generated binary PPM (P6) noise image
└── src/
    ├── main.c          # Demo: samples rng_norm(), prints mean/variance and histogram
    ├── rng_image.c     # Benchmark/visualizer: writes 518,400 RGB pixels to image.ppm
    ├── plt/
    │   ├── plt.c       # Terminal Unicode histogram implementation
    │   └── plt.h       # Plotting API
    └── rng/
        ├── rng.c       # PCG32 core + float & normal wrappers
        └── rng.h       # Public RNG API
```

## Getting Started

### Prerequisites

- A C compiler (`cc`, Clang, or GCC)
- `make`
- `entr` *(optional, only required for `make hot`)*

### Build and Run

```bash
git clone https://github.com/NaveenGadugina678/c-rng.git
cd c-rng

# Build all binaries (bin/main and bin/rng_image)
make

# Run the normal-distribution demo (1,048,576 samples + terminal histogram)
make run

# Generate image.ppm (960x540 binary PPM)
make image.ppm

# Generate and open image.ppm (macOS)
make open

# Live rebuild and run on source changes (requires entr)
make hot

# Remove build artifacts (bin/ and obj/)
make clean
```

## API Reference

### RNG (`src/rng/rng.h`)

| Function | Description |
| :--- | :--- |
| `void rng_seed(uint64_t seed, uint64_t seq)` | Seeds the global PCG32 state with an initial state and stream sequence ID. |
| `uint32_t rng_u(void)` | Returns a uniform pseudorandom `uint32_t`. |
| `float rng_f(void)` | Returns a uniform pseudorandom `float` in `[0, 1)`. |
| `float rng_norm(void)` | Returns an approximate standard normal (`mean = 0`, `variance = 1`) `float` via a 12-round Irwin–Hall sum. |

### Plotting (`src/plt/plt.h`)

| Function | Description |
| :--- | :--- |
| `void plt_hist(float* data, size_t len, size_t rows, size_t cols)` | Bins `len` samples from `data` into `cols` buckets and prints a Unicode block histogram of height `rows`. |

### Example Usage

```c
#include <stdio.h>
#include <time.h>
#include "rng/rng.h"
#include "plt/plt.h"

#define SAMPLE_COUNT (1 << 20)

int main(void) {
    static float samples[SAMPLE_COUNT];
    rng_seed(time(NULL), 1);

    for (size_t i = 0; i < SAMPLE_COUNT; i++) {
        samples[i] = rng_norm();
    }

    plt_hist(samples, SAMPLE_COUNT, 15, 46);
    return 0;
}
```

## Benchmarks

Benchmarked using `bin/rng_image` (`cc -Wall -Wextra -O3`) on a MacBook Air (`macOS`, `zsh`), timed via `make bin/rng_image && time bin/rng_image`.

- **Workload**: `1 << 26` (`67,108,864`) loop iterations, drawing 2 random values per iteration (`134,217,728` RNG calls total), writing `518,400` RGB pixels (`960 × 540`, `P6` binary PPM) to `image.ppm`.

| Run | Build / Variant | User Time | System Time | CPU | Wall Time | Exit Status |
| :--- | :--- | ---: | ---: | ---: | ---: | :--- |
| 1 | Optimized `[e.g., PCG32 / after fix]` | `0.14s` | `0.00s` | 98% | `0.149s` | Clean exit |
| 2 | Optimized `[e.g., PCG32 / after fix]` | `0.15s` | `0.00s` | 98% | `0.155s` | Clean exit |
| 3 | Optimized `[e.g., PCG32 / after fix]` | `0.15s` | `0.00s` | 98% | `0.155s` | Clean exit |
| 4 | Baseline `[e.g., rand() / before fix]` (cold post-compile) | `0.91s` | `0.01s` | 48% | `1.888s` | `zsh: abort` |
| 5 | Baseline `[e.g., rand() / before fix]` (steady-state) | `0.90s` | `0.01s` | 99% | `0.903s` | `zsh: abort` |

### Summary

- **Speedup**: **~5.9×–6.1× faster** in steady-state wall time (`0.903s` → `0.149s–0.155s`, avg `0.153s`) and **~6.1× faster** in user CPU time (`0.90s` → `0.147s` avg), while eliminating the `zsh: abort` crash present in the baseline runs.
- **Throughput (steady-state avg)**: **~439M iterations/sec** (**~877M RNG calls/sec**, peaking at **~901M RNG calls/sec** at `0.149s`), including pixel mapping and PPM file output.

## License & Attribution

- The PCG32 generator in `src/rng/rng.c` is based on the minimal PCG implementation by **M.E. O'Neill** (`pcg-random.org`, 2014), licensed under the **Apache License 2.0**.
- Add a root `LICENSE` file if you want to specify a project-wide license for the rest of the repository.