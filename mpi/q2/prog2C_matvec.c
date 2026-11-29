/* Program 2C: y = A*x using MPI_Bcast, MPI_Scatter, MPI_Gather  (M = 8)
 * Compile: mpicc prog2C_matvec.c -o prog2C     Run: mpirun -np {2,4} ./prog2C */
#include "common.h"
#define M 8

int main(int argc, char **argv) {
    int rank, p;
    MPI_CHECK(MPI_Init(&argc, &argv));
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &p));
    if (M % p != 0) {
        if (rank == 0) fprintf(stderr, "p must divide M=%d\n", M);
        MPI_Finalize(); return 1;
    }
    int rows = M / p;
    double A[M * M], x[M], y[M], y_ser[M];
    double *myA = malloc(rows * M * sizeof(double)), *myy = malloc(rows * sizeof(double));
    if (rank == 0) {
        for (int i = 0; i < M; i++) {
            x[i] = i + 1;                                   /* x[i] = i+1 */
            for (int j = 0; j < M; j++) A[i * M + j] = i + j;   /* A[i][j] = i+j */
        }
    }
    MPI_CHECK(MPI_Bcast(x, M, MPI_DOUBLE, 0, MPI_COMM_WORLD));  /* whole x to everyone */
    MPI_CHECK(MPI_Scatter(A, rows * M, MPI_DOUBLE, myA, rows * M, MPI_DOUBLE, 0, MPI_COMM_WORLD)); /* M/p rows each */
    for (int i = 0; i < rows; i++) {                        /* local mat-vec */
        myy[i] = 0;
        for (int j = 0; j < M; j++) myy[i] += myA[i * M + j] * x[j];
    }
    MPI_CHECK(MPI_Gather(myy, rows, MPI_DOUBLE, y, rows, MPI_DOUBLE, 0, MPI_COMM_WORLD)); /* assemble y */
    if (rank == 0) {
        int ok = 1;
        for (int i = 0; i < M; i++) {                       /* serial reference */
            y_ser[i] = 0;
            for (int j = 0; j < M; j++) y_ser[i] += A[i * M + j] * x[j];
            if (y[i] != y_ser[i]) ok = 0;
        }
        printf("p = %d, y = [", p);
        for (int i = 0; i < M; i++) printf("%.0f%s", y[i], i < M - 1 ? ", " : "");
        printf("]\nSerial check: %s\n", ok ? "MATCH" : "MISMATCH");
    }
    free(myA); free(myy);
    MPI_CHECK(MPI_Finalize());
    return 0;
}
