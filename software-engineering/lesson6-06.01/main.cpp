
#include "rational.hpp"
#include <print>

int main() {
	Rational a(1, 2), b(2, 3), c(2, 4);

	std::print("{} {} {} {}\n", a < b, a <= b, a > b, a >= b);
	std::print("{} {}\n", a == c, a != c);

	std::print("{} {} {}\n", a.numerator(), a.denominator(), a.value());
	std::print("{}\n", a.compare(b) < 0);
	return 0;
}
