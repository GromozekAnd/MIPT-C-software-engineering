
#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <random>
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
void quicksort(std::vector<T>& a, int lo, int hi) {
	if (lo >= hi) return;
	int j = partition(a, lo, hi);
	quicksort(a, lo, j);
	quicksort(a, j + 1, hi);
}

template <typename T>
void sort(std::vector<T>& a) {
	if (!a.empty())
		quicksort(a, 0, static_cast<int>(a.size()) - 1);
}

TEST(Sort, Empty) {
	std::vector<int> a;

	sort(a);

	EXPECT_TRUE(a.empty());
}

TEST(Sort, Single) {
	std::vector<int> a = { 1 };

	sort(a);

	EXPECT_EQ(a, (std::vector<int>{ 1 }));
}

TEST(Sort, Sorted) {
	std::vector<int> a = { 1, 2, 3, 4, 5 };

	sort(a);

	EXPECT_TRUE(std::is_sorted(a.begin(), a.end()));
}

TEST(Sort, Reverse) {
	std::vector<int> a = { 5, 4, 3, 2, 1 };

	sort(a);

	EXPECT_EQ(a, (std::vector<int>{ 1, 2, 3, 4, 5 }));
}

TEST(Sort, Duplicates) {
	std::vector<int> a = { 3, 1, 3, 2, 1, 2 };

	sort(a);

	EXPECT_EQ(a, (std::vector<int>{ 1, 1, 2, 2, 3, 3 }));
}

TEST(Sort, Negative) {
	std::vector<int> a = { 3, -1, -2, 0, 2 };

	sort(a);

	EXPECT_EQ(a, (std::vector<int>{ -2, -1, 0, 2, 3 }));
}

TEST(Sort, Doubles) {
	std::vector<double> a = { 2.5, 1.1, 3.3 };

	sort(a);

	EXPECT_EQ(a, (std::vector<double>{ 1.1, 2.5, 3.3 }));
}

TEST(Sort, RandomVsStdSort) {
	std::uniform_int_distribution distribution(-1000, 1000);

	std::default_random_engine engine(1);

	for (auto size : { 1, 2, 10, 100, 1000 }) {
		std::vector<int> a(size);

		std::ranges::generate(a, [&] { return distribution(engine); });

		auto b = a;

		sort(a);
		std::ranges::sort(b);

		EXPECT_EQ(a, b);
	}
}

class Size : public testing::TestWithParam < int > {};

TEST_P(Size, Sorted) {
	std::vector<int> a(GetParam());

	std::ranges::iota(a, 1);
	std::ranges::reverse(a);

	sort(a);

	EXPECT_TRUE(std::is_sorted(a.begin(), a.end()));
}

INSTANTIATE_TEST_SUITE_P(Sort, Size, testing::Values(0, 1, 2, 10, 100, 1000));
