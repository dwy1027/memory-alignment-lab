# memory-alignment-lab

C experiment that multiplies two 128x128 matrices stored in 64-byte-aligned buffers. It compares a naive triple loop with a 32x32 tiled loop, checks that both results match, and prints average wall-clock times for each method.

## What it does

- Allocates four matrices with `posix_memalign` (64-byte alignment)
- Fills the input matrices with simple repeating values
- Computes one product with naive i-j-k multiplication
- Computes the same product with tiled multiplication (block size 32)
- Verifies that corresponding entries differ by at most `1e-9`
- Times each multiplication over 10 repetitions after a warm-up run

The code is based on a data-alignment presentation covering Roofline analysis, false sharing, and loop tiling. This repository only implements the aligned-buffer matrix multiply check and a local timing comparison.

## Requirements

- A C compiler such as GCC or Clang
- POSIX `posix_memalign` and `clock_gettime`

## Build and run

```sh
gcc -Wall -Wextra -O2 main.c -o demo -lm
./demo
```

The program prints whether the two results match, then the average times. Those times depend on the machine, compiler, and flags. They are a local comparison, not published benchmark results.

## Status

This is a small demonstration. It does not include Roofline plots, false-sharing measurements, or other metrics from the original presentation. Historical slide metrics are not independently verified here.
