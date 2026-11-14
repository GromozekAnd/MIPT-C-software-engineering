
// 04.03

#include <print>

double maximum(double x) { return x; }

template <typename... Args>
double maximum(double x, Args... args) {
	double m = maximum(args...);
	return x > m ? x : m;
}

double minimum(double x) { return x; }

template <typename... Args>
double minimum(double x, Args... args) {
	double m = minimum(args...);
	return x < m ? x : m;
}

template <typename... Args>
double sum(Args... args) {
	return (args + ...); 
}

template <typename... Args>
double mean(Args... args) {
	return (args + ...) / sizeof...(args);
}

int main() {
	std::print("max = {}\n", maximum(3.0, 1.5, 7.25, 2.0));
	std::print("min = {}\n", minimum(3.0, 1.5, 7.25, 2.0));
	std::print("sum = {}\n", sum(3.0, 1.5, 7.25, 2.0));
	std::print("mean = {}\n", mean(3.0, 1.5, 7.25, 2.0));
	return 0;
}