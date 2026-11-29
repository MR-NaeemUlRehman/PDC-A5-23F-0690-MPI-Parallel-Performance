/* Program 1B: Ring exchange - blocking (even/odd ordering) and non-blocking versions.
 * Compile: mpicc prog1B_ring.c -o prog1B     Run: mpirun -np 4 ./prog1B   (also -np 6)
 * NOTE: even/odd ordering is deadlock-free for EVEN p. (For odd p the two even ranks
 * p-1 and 0 are adjacent, so the program falls back to Version 2 only.) */
#include "common.h"
#define TAG 7

int main(int argc, char **argv) {
    int rank, p;
    MPI_CHECK(MPI_Init(&argc, &argv));
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &p));
    int next = (rank + 1) % p, prev = (rank - 1 + p) % p;   /* ring neighbours */
    int sendv = rank, recvv = -1;
    MPI_Status st;

    /* ---------- Version 1: blocking, ordered to avoid deadlock ---------- */
    if (p % 2 == 0) {
        if (rank == 0) printf("=== Version 1: blocking MPI_Send/MPI_Recv (even sends first) ===\n");
        MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));             /* tidy output separation */
        if (rank % 2 == 0) {
            MPI_CHECK(MPI_Send(&sendv, 1, MPI_INT, next, TAG, MPI_COMM_WORLD));        /* even: send first */
            MPI_CHECK(MPI_Recv(&recvv, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &st));   /* then receive */
        } else {
            MPI_CHECK(MPI_Recv(&recvv, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &st));   /* odd: receive first */
            MPI_CHECK(MPI_Send(&sendv, 1, MPI_INT, next, TAG, MPI_COMM_WORLD));        /* then send */
        }
        for (int r = 0; r < p; r++) {                       /* print in rank order */
            MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
            if (r == rank) { printf("Process %d: sent %d to P%d, received %d from P%d\n",
                                    rank, sendv, next, recvv, prev); fflush(stdout); }
        }
    } else if (rank == 0) {
        printf("Odd p: skipping Version 1 (even/odd ordering needs even p)\n");
    }

    /* ---------- Version 2: non-blocking, always safe ---------- */
    MPI_Request reqs[2];
    recvv = -1;
    MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
    if (rank == 0) printf("=== Version 2: non-blocking MPI_Isend/MPI_Irecv + MPI_Waitall ===\n");
    MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
    MPI_CHECK(MPI_Irecv(&recvv, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &reqs[0])); /* post receive */
    MPI_CHECK(MPI_Isend(&sendv, 1, MPI_INT, next, TAG, MPI_COMM_WORLD, &reqs[1])); /* post send */
    MPI_CHECK(MPI_Waitall(2, reqs, MPI_STATUSES_IGNORE));                          /* complete both */
    for (int r = 0; r < p; r++) {
        MPI_CHECK(MPI_Barrier(MPI_COMM_WORLD));
        if (r == rank) { printf("Process %d: sent %d to P%d, received %d from P%d\n",
                                rank, sendv, next, recvv, prev); fflush(stdout); }
    }
    MPI_CHECK(MPI_Finalize());
    return 0;
}
