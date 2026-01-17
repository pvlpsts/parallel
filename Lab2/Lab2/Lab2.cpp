#include <iostream>
#include <iomanip>
#include <memory>
#include <cstring>
#include <omp.h>
#include<chrono>
#include<vector>


using namespace std::chrono;

unsigned sum_seq(const unsigned*, size_t);
unsigned sum_omp(const unsigned*, size_t);
unsigned sum_rr(const unsigned*, size_t);
unsigned sum_rr_fs(const unsigned*, size_t);

auto generate(size_t n) {
    std::vector<unsigned> v(n);
    for (size_t i = 0; i < n; ++i)
        v[i] = i;
    return v;
}

const size_t N = (1u << 23);

/*int main()
{
    constexpr size_t N = 1u<<22;
    {
        auto input = generate(N);
        auto t1 = steady_clock::now();
        auto s = sum_seq(input.data(), input.size());
        auto t2 = steady_clock::now();
        std::cout << "sum_seq: " << std::hex << s << std::dec << ", time: " << duration_cast<milliseconds>(t2 - t1).count() <<std::endl;
    }
    {
        auto input = generate(N);
        auto t1 = steady_clock::now();
        auto s = sum_omp(input.data(), input.size());
        auto t2 = steady_clock::now();
        std::cout << "sum_omp: " << std::hex << s << std::dec << ", time: " << duration_cast<milliseconds>(t2 - t1).count() << std::endl;
    }
    {
        auto input = generate(N);
        auto t1 = steady_clock::now();
        auto s = sum_rr(input.data(), input.size());
        auto t2 = steady_clock::now();
        std::cout << "sum_rr: " << std::hex << s << std::dec << ", time: " << duration_cast<milliseconds>(t2 - t1).count() << std::endl;
    }
    {
        auto input = generate(N);
        auto t1 = steady_clock::now();
        auto s = sum_rr_fs(input.data(), input.size());
        auto t2 = steady_clock::now();
        std::cout << "sum_rr_fs: " << std::hex << s << std::dec << ", time: " << duration_cast<milliseconds>(t2 - t1).count() << std::endl;
    }

    return 0;
}*/
