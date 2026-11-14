
// 04.01

#include <iostream>
#include <print>
#include <utility>
#include <vector>

template <typename T>
int partition(std::vector<T>& a, int lo, int hi) {
	int mid = lo + (hi - lo) / 2;
	if (a[mid] < a[lo]) std::swap(a[mid], a[lo]);
	if (a[hi] < a[lo]) std::swap(a[hi], a[lo]);
	if (a[hi] < a[mid]) std::swap(a[hi], a[mid]);
	std::swap(a[lo], a[mid]);   //опорный - медиана из трёх, ставим в начало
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
void quicksort(std::vector<T>& a, int lo, int hi) {
	if (lo >= hi) return;
	int j = partition(a, lo, hi);
	quicksort(a, lo, j);
	quicksort(a, j + 1, hi);
}

int main() {
	std::vector<int> a;
	int x;
	while (std::cin >> x)
		a.push_back(x);
	if (!a.empty())
		quicksort(a, 0, static_cast<int>(a.size()) - 1);
	for (int v : a)
		std::print("{} ", v);

	std::vector<double> d{2.5, 1.1, 3.3};
	quicksort(d, 0, static_cast<int>(d.size()) - 1);
	for (double v : d)
		std::print("{} ", v);
	std::print("\n");
	return 0;
}
