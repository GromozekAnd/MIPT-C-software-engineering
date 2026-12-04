
#include <cmath>
#include <iostream>
#include <optional>
#include <print>
#include <utility>
#include <variant>

std::optional < std::variant < double, std::pair < double, double >, std::monostate > > solve(double a, double b, double c) {
	const double eps = 1e-9;

	if (std::abs(a) < eps) {
		if (std::abs(b) < eps) {
			if (std::abs(c) < eps)
				return std::monostate{};
			return std::nullopt;
		}

		double x = -c / b;
		if (x == 0.0) x = 0.0;
		return x;
	}

	double D = b * b - 4.0 * a * c;
	if (std::abs(D) < eps) {
		double x = -b / (2.0 * a);
		if (x == 0.0) x = 0.0;
		return x;
	}
	if (D < 0.0)
		return std::nullopt;

	double sqrtD = std::sqrt(D);
	double x1 = (-b + sqrtD) / (2.0 * a);
	double x2 = (-b - sqrtD) / (2.0 * a);
	if (x1 == 0.0) x1 = 0.0;
	if (x2 == 0.0) x2 = 0.0;
	return std::make_pair(x1, x2);
}

int main() {
	double a = 0.0, b = 0.0, c = 0.0;
	std::cin >> a >> b >> c;

	auto roots = solve(a, b, c);

	if (!roots.has_value()) {
		std::print("корней нет\n");
		return 0;
	}

	if (auto* one = std::get_if < double > (&roots.value())) {
		std::print("один корень: x = {}\n", *one);
		return 0;
	}

	if (auto* two = std::get_if < std::pair < double, double > > (&roots.value())) {
		std::print("два корня: x1 = {}, x2 = {}\n", two->first, two->second);
		return 0;
	}

	std::print("x - любой\n");
	return 0;
}
