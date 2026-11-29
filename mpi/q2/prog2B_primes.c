/* Program 2B: Distributed prime counter with MPI_Bcast + MPI_Gather
 * Compile: mpicc prog2B_primes.c -o prog2B -lm     Run: mpirun -np 4 ./prog2B 2 100000 */
#include "common.h"
#include <math.h>

static int is_prime(long n) {            /* trial division up to sqrt(n) */
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (long d = 3; d * d <= n; d += 2) if (n % d == 0) return 0;
    return 1;
}

int main(int argc, char **argv) {
    int rank, p;
    MPI_CHECK(MPI_Init(&argc, &argv));
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &p));
    long ab[2] = {0, 0};                                  /* packed {a, b} */
    if (rank == 0) {
        if (argc != 3) { fprintf(stderr, "Usage: %s a b\n", argv[0]); MPI_Abort(MPI_COMM_WORLD, 1); }
        ab[0] = atol(argv[1]); ab[1] = atol(argv[2]);
        if (ab[0] > ab[1]) { fprintf(stderr, "need a <= b\n"); MPI_Abort(MPI_COMM_WORLD, 1); }
    }
    MPI_CHECK(MPI_Bcast(ab, 2, MPI_LONG, 0, MPI_COMM_WORLD));  /* ONE bcast for both values */
    long a = ab[0], b = ab[1];
    long total_n = b - a + 1, chunk = (total_n + p - 1) / p;   /* ceil division */
    long lo = a + rank * chunk, hi = a + (rank + 1) * chunk - 1;
    if (hi > b) hi = b;                                        /* last rank may get less */
    long local = 0;
    for (long n = lo; n <= hi; n++) local += is_prime(n);      /* local count */

    long *counts = NULL;
    if (rank == 0) counts = malloc(p * sizeof(long));
    MPI_CHECK(MPI_Gather(&local, 1, MPI_LONG, counts, 1, MPI_LONG, 0, MPI_COMM_WORLD)); /* collect */
    if (rank == 0) {
        long total = 0;
        for (int r = 0; r < p; r++) {
            long l = a + r * chunk, h = a + (r + 1) * chunk - 1; if (h > b) h = b;
            printf("Process %d: range [%ld, %ld] -> %ld primes\n", r, l, h, counts[r]);
            total += counts[r];
        }
        printf("Total primes between %ld and %ld: %ld\n", a, b, total);
        free(counts);
    }
    MPI_CHECK(MPI_Finalize());
    return 0;
}
