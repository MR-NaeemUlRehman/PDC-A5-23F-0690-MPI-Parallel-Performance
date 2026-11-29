/* Program 1A: Point-to-point chain  42 -> 84 -> 94 -> printed by P3
 * Compile: mpicc prog1A_chain.c -o prog1A     Run: mpirun -np 4 ./prog1A */
#include "common.h"
#define TAG_01 100   /* tag for P0 -> P1 */
#define TAG_12 101   /* tag for P1 -> P2 */
#define TAG_23 102   /* tag for P2 -> P3 */

int main(int argc, char **argv) {
    int rank, size, x;
    MPI_Status st;
    MPI_CHECK(MPI_Init(&argc, &argv));                    /* start MPI runtime */
    MPI_CHECK(MPI_Comm_rank(MPI_COMM_WORLD, &rank));      /* my id */
    MPI_CHECK(MPI_Comm_size(MPI_COMM_WORLD, &size));      /* number of processes */

    if (size != 4) {                                      /* program needs exactly 4 */
        if (rank == 0) fprintf(stderr, "Run with exactly 4 processes (mpirun -np 4)\n");
        MPI_Finalize();                                   /* clean shutdown */
        return 1;
    }
    if (rank == 0) {
        x = 42;
        printf("P0: initial x = %d, sending %d to P1\n", x, x);
        MPI_CHECK(MPI_Send(&x, 1, MPI_INT, 1, TAG_01, MPI_COMM_WORLD)); /* blocking send to P1 */
    } else if (rank == 1) {
        MPI_CHECK(MPI_Recv(&x, 1, MPI_INT, 0, TAG_01, MPI_COMM_WORLD, &st)); /* receive from P0 */
        int recvd = x; x *= 2;
        printf("P1: received %d, multiplied by 2 -> sending %d to P2\n", recvd, x);
        MPI_CHECK(MPI_Send(&x, 1, MPI_INT, 2, TAG_12, MPI_COMM_WORLD));      /* send to P2 */
    } else if (rank == 2) {
        MPI_CHECK(MPI_Recv(&x, 1, MPI_INT, 1, TAG_12, MPI_COMM_WORLD, &st)); /* receive from P1 */
        int recvd = x; x += 10;
        printf("P2: received %d, added 10 -> sending %d to P3\n", recvd, x);
        MPI_CHECK(MPI_Send(&x, 1, MPI_INT, 3, TAG_23, MPI_COMM_WORLD));      /* send to P3 */
    } else {
        MPI_CHECK(MPI_Recv(&x, 1, MPI_INT, 2, TAG_23, MPI_COMM_WORLD, &st)); /* receive from P2 */
        printf("P3: received %d. FINAL VALUE = %d\n", x, x);
    }
    MPI_CHECK(MPI_Finalize());                            /* end MPI runtime */
    return 0;
}
