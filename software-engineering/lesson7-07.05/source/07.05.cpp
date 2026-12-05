
#include <benchmark/benchmark.h>

#include <utility>
#include <vector>

template <typename T>
int partition(std::vector<T>& a, int lo, int hi) {
	int mid = lo + (hi - lo) / 2;
	if (a[mid] < a[lo]) std::swap(a[mid], a[lo]);
	if (a[hi] < a[lo]) std::swap(a[hi], a[lo]);
	if (a[hi] < a[mid]) std::swap(a[hi], a[mid]);
	std::swap(a[lo], a[mid]);
	T p = a[lo];
	int i = lo - 1, j = hi + 1;
	while (true) {
		do { ++i; } while (a[i] < p);
		do { --j; } while (p < a[j]);
		if (i >= j) return j;
		std::swap(a[i], a[j]);
	}
}

template <typename T>
void insertion_sort(std::vector<T>& a, int lo, int hi) {
	for (int i = lo + 1; i <= hi; ++i) {
		T x = a[i];
		int j = i - 1;
		while (j >= lo && x < a[j]) {
			a[j + 1] = a[j];
			--j;
		}
		a[j + 1] = x;
	}
}

template <typename T>
void hybrid_sort(std::vector<T>& a, int lo, int hi, int threshold) {
	if (lo >= hi) return;

	if (hi - lo + 1 <= threshold) {
		insertion_sort(a, lo, hi);
		return;
	}

	int j = partition(a, lo, hi);

	hybrid_sort(a, lo, j, threshold);
	hybrid_sort(a, j + 1, hi, threshold);
}

void sort_benchmark(benchmark::State& state) {
	auto threshold = static_cast<int>(state.range(0));

	for (auto element : state) {
		std::vector<double> a(10000);

		for (auto i = 0uz; i < std::size(a); ++i)
			a[i] = static_cast<double>(std::size(a) - i);

		hybrid_sort(a, 0, static_cast<int>(std::size(a)) - 1, threshold);

		benchmark::DoNotOptimize(a);
	}
}

BENCHMARK(sort_benchmark)->DenseRange(0, 128, 16);

BENCHMARK(sort_benchmark)->Arg(256)->Arg(512)->Arg(1024);

int main() {
	benchmark::RunSpecifiedBenchmarks();
}
