#include <omp.h>
#include "num_threads.h"

static unsigned g_thread_count = omp_get_num_procs();

unsigned get_num_threads()
{
    return g_thread_count;
}

unsigned set_num_threads(unsigned T) {
    unsigned old = g_thread_count;
    omp_set_num_threads(T);
    g_thread_count = T;
    return old;
}