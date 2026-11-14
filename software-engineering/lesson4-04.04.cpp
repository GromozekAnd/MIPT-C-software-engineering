
// 04.04

#include <print>
#include <vector>

template <typename C>
void handle(C& c, int x) {   //int вставляем, прочее уйдет во вторую перегрузку
	c.push_back(x);
}

template <typename C, typename T>
void handle(C& c, T) {
}

template <typename C, typename... Args>
void insert(C& c, Args... args) {
	(handle(c, args), ...);
}

int main() {
	std::vector<int> v;
	insert(v, 1, 2.5, 3, 'x', 4);
	for (int x : v)
		std::print("{} ", x);
	std::print("\n");
	return 0;
}
