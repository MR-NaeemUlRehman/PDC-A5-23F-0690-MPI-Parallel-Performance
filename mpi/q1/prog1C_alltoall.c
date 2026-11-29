/* Program 1C: All-to-all exchange using only MPI_Send / MPI_Recv.
 * Compile: mpicc prog1C_alltoall.c -o prog1C     Run: mpirun -np 3 ./prog1C
 *
 * DEADLOCK-FREE STRATEGY: the exchange is done in p rounds. In round i ONLY rank i
 * sends (one message to each other process) while every other rank posts a matching
 * receive from i. A sender never waits on a receiver that is itself blocked in a
 * send, so no circular wait can form (even if MPI_Send behaves synchronously). */
#include "common.h"

int main(int argc, char **argv) {
    int rank, p;
    MPI_Status st;
    MPI_CHECK(MPI_Init(&argc, &argv));
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &p));

    int *local_data = malloc(p * sizeof(int)), *recv_buf = malloc(p * sizeof(int));
    if (!local_data || !recv_buf) { fprintf(stderr, "malloc failed\n"); MPI_Abort(MPI_COMM_WORLD, 1); }
    for (int i = 0; i < p; i++) local_data[i] = rank * 10 + i;   /* data to hand to process i */
    recv_buf[rank] = local_data[rank];                            /* own element stays local */

    for (int round = 0; round < p; round++) {
        if (rank == round) {
            for (int j = 0; j < p; j++)
                if (j != rank)                                    /* send local_data[j] to P_j */
                    MPI_CHECK(MPI_Send(&local_data[j], 1, MPI_INT, j, 0, MPI_COMM_WORLD));
        } else {
            /* receive the element that 'round' addressed to me, store at index = sender */
            MPI_CHECK(MPI_Recv(&recv_buf[round], 1, MPI_INT, round, 0, MPI_COMM_WORLD, &st));
        }
    }

    int ok = 1;
    for (int i = 0; i < p; i++) if (recv_buf[i] != i * 10 + rank) ok = 0;  /* verification */
    for (int r = 0; r < p; r++) {                                 /* ordered printing */
        MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
        if (r == rank) {
            printf("Process %d recv_buf = [", rank);
            for (int i = 0; i < p; i++) printf("%d%s", recv_buf[i], i < p - 1 ? ", " : "");
            printf("]  %s\n", ok ? "(verified: recv_buf[i] == i*10 + rank)" : "(MISMATCH!)");
            fflush(stdout);
        }
    }
    free(local_data); free(recv_buf);
    MPI_CHECK(MPI_Finalize());
    return 0;
}
