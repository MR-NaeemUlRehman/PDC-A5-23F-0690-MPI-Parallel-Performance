/* Program 2A: Parallel array sum with MPI_Scatter + MPI_Reduce
 * Compile: mpicc prog2A_sum.c -o prog2A     Run: mpirun -np {1,2,4} ./prog2A */
#include "common.h"
#define N 1000000

int main(int argc, char **argv) {
    int rank, p;
    MPI_CHECK(MPI_Init(&argc, &argv));
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &p));
    if (N % p != 0) {                       /* MPI_Scatter needs equal chunks */
        if (rank == 0) fprintf(stderr, "N must be divisible by p\n");
        MPI_Finalize(); return 1;
    }
    int chunk = N / p;
    int *arr = NULL, *part = malloc(chunk * sizeof(int));
    if (rank == 0) {
        arr = malloc(N * sizeof(int));
        for (int i = 0; i < N; i++) arr[i] = i + 1;            /* arr[i] = i+1 */
    }
    MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));                    /* sync before timing */
    double t0 = MPI_Wtime();
    MPI_CHECK(MPI_Scatter(arr, chunk, MPI_INT, part, chunk, MPI_INT, 0, MPI_COMM_WORLD)); /* distribute */
    long long local = 0, global = 0;
    for (int i = 0; i < chunk; i++) local += part[i];          /* local partial sum */
    MPI_CHECK(MPI_Reduce(&local, &global, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD)); /* combine */
    MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
    double t1 = MPI_Wtime();
    if (rank == 0) {
        long long expect = (long long)N * (N + 1) / 2;
        printf("p = %d | global sum = %lld | expected = %lld | %s\n", p, global, expect,
               global == expect ? "PASS" : "FAIL");
        printf("Elapsed parallel time: %.6f s\n", t1 - t0);
        free(arr);
    }
    free(part);
    MPI_CHECK(MPI_Finalize());
    return 0;
}
