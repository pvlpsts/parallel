#include <omp.h>
#include <chrono>
#include <vector>
#include <iostream>
#include <fstream>
#include <iomanip>
#include "num_threads.h"

using namespace std::chrono;

unsigned sum_seq(const unsigned*, size_t);
unsigned sum_omp(const unsigned*, size_t);
unsigned sum_rr(const unsigned*, size_t);
unsigned sum_rr_fs(const unsigned*, size_t);
unsigned sum_fs(const unsigned*, size_t);
unsigned sum_loc(const unsigned*, size_t);
unsigned sum_loc_reduce(const unsigned*, size_t);

std::vector<unsigned> generate(size_t n) {
    std::vector<unsigned> v(n);
    for (size_t i = 0; i < n; ++i)
        v[i] = i;
    return v;
}

struct exp_result {
    double time, speedup, efficiency;
    unsigned T, result;
};

std::vector<exp_result> conduct_experiment(unsigned(*sum)(const unsigned*, size_t), size_t problem_size) {
    auto v = generate(problem_size);
    unsigned max_threads = omp_get_num_procs();

    std::vector<exp_result> results;
    results.reserve(max_threads);

    set_num_threads(1);
    auto t1_seq = steady_clock::now();
    auto res_seq = sum(v.data(), v.size());
    auto t2_seq = steady_clock::now();
    auto time_seq = duration_cast<nanoseconds>(t2_seq - t1_seq).count();

    exp_result seq_result;
    seq_result.T = 1;
    seq_result.time = time_seq / 1e6;
    seq_result.result = res_seq;
    seq_result.speedup = 1.0;
    seq_result.efficiency = 1.0;
    results.push_back(seq_result);

    for (int n = 2; n <= max_threads; ++n) {
        set_num_threads(n);
        auto t1 = steady_clock::now();
        auto res = sum(v.data(), v.size());
        auto t2 = steady_clock::now();
        auto time_par = duration_cast<nanoseconds>(t2 - t1).count();

        exp_result result;
        result.T = n;
        result.time = time_par / 1e6;

        if (time_par > 0) {
            result.speedup = static_cast<double>(time_seq) / time_par;
            result.efficiency = result.speedup / n;
        }
        else {
            result.speedup = 0.0;
            result.efficiency = 0.0;
        }

        result.result = res;
        results.push_back(result);
    }

    return results;
}

void create_csv(unsigned(*sum)(const unsigned*, size_t), const std::string& function_name) {
    constexpr size_t N = 1 << 22;
    auto retvec = conduct_experiment(sum, N);

    std::string filename = "results_" + function_name + ".csv";
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << filename << std::endl;
        return;
    }

    file << "Threads,Time(ms),Speedup,Efficiency,Result\n";

    std::cout << "Function: " << function_name << "\n";
    std::cout << "Threads,Time(ms),Speedup,Efficiency,Result\n";

    for (size_t i = 0; i < retvec.size(); ++i) {
        file << retvec[i].T << ','
            << retvec[i].time << ','
            << retvec[i].speedup << ','
            << retvec[i].efficiency << ','
            << "0x" << std::hex << retvec[i].result << '\n';

        std::cout << retvec[i].T << ','
            << retvec[i].time << ','
            << retvec[i].speedup << ','
            << retvec[i].efficiency << ','
            << "0x" << std::hex << retvec[i].result << '\n';
    }

    file.close();
    std::cout << "Results saved to: " << filename << "\n\n";
}

int main() {
    create_csv(sum_seq, "sequential");
    create_csv(sum_omp, "openmp");
    create_csv(sum_rr, "round_robin");
    create_csv(sum_rr_fs, "round_robin_false_sharing");
    create_csv(sum_fs, "false_sharing");
    create_csv(sum_loc, "local");
    create_csv(sum_loc_reduce, "local_reduce");

    return 0;
}