/* common.h - shared error-checking macro for all MPI programs */
#ifndef COMMON_H
#define COMMON_H
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
/* Abort the whole job if any MPI call returns something other than MPI_SUCCESS */
#define MPI_CHECK(call) do { int _e = (call); if (_e != MPI_SUCCESS) { \
    char _m[MPI_MAX_ERROR_STRING]; int _l; MPI_Error_string(_e, _m, &_l); \
    fprintf(stderr, "MPI error at %s:%d -> %s\n", __FILE__, __LINE__, _m); \
    MPI_Abort(MPI_COMM_WORLD, _e); } } while (0)
#endif
