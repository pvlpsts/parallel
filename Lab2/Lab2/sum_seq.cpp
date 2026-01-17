#include<omp.h>
#include<stdlib.h>
#include<thread>
#include<vector>
#include<memory>
#include<mutex>
#include "num_threads.h"

unsigned sum_seq(const unsigned* v, size_t n) {
    unsigned res = 0;
    for (int i = 0; i < n; i++) {
        res += v[i];
    }
    return res;
}

unsigned sum_omp(const unsigned* v, size_t n) {
    unsigned res = 0;
#pragma omp parallel for reduction(+:res)
    for (int i = 0; i < n; ++i) {
        res += v[i];
    }
    return res;
}

unsigned sum_rr(const unsigned* v, size_t n) {
    unsigned* partial_sums = (unsigned*)malloc(omp_get_num_procs() * sizeof(unsigned));
    unsigned s = 0;
#pragma omp parallel
    {
        unsigned t = omp_get_thread_num();
        unsigned T = get_num_threads();
        partial_sums[t] = 0;
        for (unsigned i = t; i < n; i += T)
            partial_sums[t] += v[i];
    }
    for (size_t t = 0; t < get_num_threads(); t++)
        s += partial_sums[t];
    return s;
}

#define CACHE_SIZE 64
unsigned sum_rr_fs(const unsigned* v, size_t n) {
    unsigned* partial, T;
#pragma omp parallel shared(T)
    {
        unsigned t = omp_get_thread_num();
#pragma omp single
        {
            T = get_num_threads();
            partial = static_cast<unsigned*>(calloc(T, CACHE_SIZE));
        }
        for (size_t i = t; i < n; i += T) {
            partial[(t * CACHE_SIZE) / sizeof(unsigned)] += v[i];
        }
    }

    unsigned s = 0;
        
    for (size_t t = 0; t < T; t++)
        s += partial[t * CACHE_SIZE / sizeof(unsigned)];

    return s;
}

union partial_t {
    unsigned v;
    char d[64];
};

unsigned sum_fs(const unsigned* v, size_t n) {
    unsigned P = std::thread::hardware_concurrency();
    auto partial_sums = std::make_unique<unsigned[]>(P);
    std::fill_n(partial_sums.get(), P, 0);
    std::vector<std::thread> workers(P - 1);

    auto worker_proc = [&](unsigned t) {
        unsigned sum = 0;
        for (size_t i = t; i < n; i += P) {
            sum += v[i];
        }
        partial_sums[t] = sum;
    };

    for (unsigned t = 0; t < P - 1; ++t) {
        workers[t] = std::thread(worker_proc, t + 1);
    }

    worker_proc(0);

    for (unsigned t = 0; t < P - 1; ++t) {
        workers[t].join();
    }

    unsigned result = 0;
    for (unsigned t = 0; t < P; ++t) {
        result += partial_sums[t];
    }

    return result;
}

unsigned sum_loc(const unsigned* v, size_t n) {
    unsigned T = get_num_threads();
    std::vector<std::thread> workers(T - 1);
    std::mutex mtx;
    unsigned s = 0;

    auto worker_proc = [v, n, T, &s, &mtx](unsigned t) {
        unsigned a = n % T;
        unsigned b = n / T;

        size_t start, end;
        if (t < a) {
            start = t * (b + 1);
            end = start + (b + 1);
        }
        else {
            start = a * (b + 1) + (t - a) * b;
            end = start + b;
        }

        unsigned res = 0;
        for (size_t i = start; i < end; i++)
            res += v[i];
        {
            std::scoped_lock<std::mutex> lock(mtx);
            s += res;
        }
    };

    for (unsigned t = 0; t < T - 1; ++t) {
        workers[t] = std::thread(worker_proc, t + 1);
    }

    worker_proc(0);

    for (unsigned t = 0; t < T - 1; ++t)
        workers[t].join();

    return s;
}

unsigned sum_loc_reduce(const unsigned* v, size_t n) {
    unsigned T = get_num_threads();
    std::vector<std::thread> workers(T - 1);
    auto partial_sums = std::make_unique<unsigned[]>(T);
    std::fill_n(partial_sums.get(), T, 0);
    unsigned result = 0;

    auto worker_proc = [v, n, T, &partial_sums](unsigned t) {
        unsigned a = n % T;
        unsigned b = n / T;

        size_t start, end;
        if (t < a) {
            start = t * (b + 1);
            end = start + (b + 1);
        }
        else {
            start = a * (b + 1) + (t - a) * b;
            end = start + b;
        }

        unsigned res = 0;
        for (size_t i = start; i < end; i++) {
            res += v[i];
        }
        partial_sums[t] = res;
    };

    for (unsigned t = 0; t < T - 1; ++t)
        workers[t] = std::thread(worker_proc, t + 1);

    worker_proc(0);

    for (unsigned t = 0; t < T - 1; ++t)
        workers[t].join();

    for (unsigned t = 0; t < T; ++t)
        result += partial_sums[t];

    return result;
}