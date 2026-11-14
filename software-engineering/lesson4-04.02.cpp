
// 04.02

#include <compare>
#include <print>

template <typename T>
class Rational {
	T num, den;
public:
	Rational(T n, T d) : num(n), den(d) {}

	friend auto operator<=>(const Rational& l, const Rational& r) {   //int даст strong_ordering, double - partial
		return l.num * r.den <=> r.num * l.den;
	}
	friend bool operator==(const Rational& l, const Rational& r) {
		return l.num * r.den == r.num * l.den;
	}
};

int main() {
	Rational<int> a(1, 2), b(2, 3);
	Rational<double> c(0.5, 1.5), d(1.0, 2.0);
	std::print("{} {} {} {}\n", a < b, a <= b, a > b, a >= b);
	std::print("{} {} {} {}\n", c < d, c <= d, c > d, c >= d);
	return 0;
}
