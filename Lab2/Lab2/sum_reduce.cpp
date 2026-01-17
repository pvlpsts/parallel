#include <iostream>
#include "Barrier.cpp"
#include "num_threads.cpp"
#include "sum_seq.cpp"

std::pair<size_t, size_t> get_subvector(size_t n, unsigned t, unsigned T) {

};

unsigned sum_reduce_cpp(const unsigned* v, size_t n) {
	unsigned T = get_num_threads();
	std::vector<std::thread> workers;
	barrier bar{ T };
	auto partial_sums = std::make_unique<partial_t[]>(T);

	auto worker_proc = [v, n, T, &bar, &partial_sums](unsigned t) {
		auto [b, e] = get_subvector(n, t, T);
		unsigned r = 0;
		for (size_t i = b; i < e; ++i) {
			r += v[i];
		}
		partial_sums[t].v = r;
		for (size_t step = 1, rem = 2; step < T; step = rem, rem *= 2) {
			bar.arrive_and_wait();
			if (t % rem == 0 && t + step < T) {
				partial_sums[t].v += partial_sums[t + step].v;
			}
		}
	};

	for (unsigned t = 0; t < T - 1; ++t) {
		workers[t] = std::thread(worker_proc, t + 1);
	}

	worker_proc(0);

	for (unsigned t = 0; t < T - 1; ++t) {
		workers[t].join();
	}

	return partial_sums[0].v;
}