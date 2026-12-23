#define _POSIX_C_SOURCE 200809L

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 128
#define B 32
#define REPEATS 10

static int alloc_aligned(double **ptr)
{
    return posix_memalign((void **)ptr, 64, (size_t)N * (size_t)N * sizeof(double));
}

static void fill_inputs(double *a, double *b, double *c, double *d)
{
    for (int i = 0; i < N * N; i++) {
        a[i] = (double)(i % 13);
        b[i] = (double)(i % 7);
        c[i] = 0.0;
        d[i] = 0.0;
    }
}

static void zero_matrix(double *m)
{
    for (int i = 0; i < N * N; i++) {
        m[i] = 0.0;
    }
}

static void naive_multiply(const double *a, const double *b, double *c)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                c[i * N + j] += a[i * N + k] * b[k * N + j];
            }
        }
    }
}

static void tiled_multiply(const double *a, const double *b, double *d)
{
    for (int ii = 0; ii < N; ii += B) {
        for (int kk = 0; kk < N; kk += B) {
            for (int jj = 0; jj < N; jj += B) {
                for (int i = ii; i < ii + B; i++) {
                    for (int k = kk; k < kk + B; k++) {
                        for (int j = jj; j < jj + B; j++) {
                            d[i * N + j] += a[i * N + k] * b[k * N + j];
                        }
                    }
                }
            }
        }
    }
}

static double monotonic_seconds(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return -1.0;
    }
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static int results_match(const double *c, const double *d)
{
    for (int i = 0; i < N * N; i++) {
        if (fabs(c[i] - d[i]) > 1e-9) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    double *a = NULL;
    double *b = NULL;
    double *c = NULL;
    double *d = NULL;
    double naive_total = 0.0;
    double tiled_total = 0.0;
    int repeat;

    if (alloc_aligned(&a) || alloc_aligned(&b) || alloc_aligned(&c) ||
        alloc_aligned(&d)) {
        fprintf(stderr, "posix_memalign failed\n");
        free(a);
        free(b);
        free(c);
        free(d);
        return 1;
    }

    fill_inputs(a, b, c, d);

    /* Warm-up so the first timed run is less affected by cold caches. */
    naive_multiply(a, b, c);
    tiled_multiply(a, b, d);

    for (repeat = 0; repeat < REPEATS; repeat++) {
        double t0;
        double t1;

        zero_matrix(c);
        t0 = monotonic_seconds();
        naive_multiply(a, b, c);
        t1 = monotonic_seconds();
        if (t0 < 0.0 || t1 < 0.0) {
            fprintf(stderr, "clock_gettime failed\n");
            free(a);
            free(b);
            free(c);
            free(d);
            return 1;
        }
        naive_total += t1 - t0;

        zero_matrix(d);
        t0 = monotonic_seconds();
        tiled_multiply(a, b, d);
        t1 = monotonic_seconds();
        if (t0 < 0.0 || t1 < 0.0) {
            fprintf(stderr, "clock_gettime failed\n");
            free(a);
            free(b);
            free(c);
            free(d);
            return 1;
        }
        tiled_total += t1 - t0;
    }

    if (!results_match(c, d)) {
        fprintf(stderr, "Naive and tiled results differ\n");
        free(a);
        free(b);
        free(c);
        free(d);
        return 2;
    }

    printf("Aligned tiled and naive results match\n");
    printf("Matrix size: %dx%d, tile size: %d, repeats: %d\n", N, N, B, REPEATS);
    printf("Naive average: %.6f s\n", naive_total / (double)REPEATS);
    printf("Tiled average: %.6f s\n", tiled_total / (double)REPEATS);

    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}
