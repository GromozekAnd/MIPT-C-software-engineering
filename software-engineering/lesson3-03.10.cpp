
// 03.10

#include <compare>
#include <print>

class Rational {
	int num, den;
public:
	Rational(int n, int d) : num(n), den(d) {}

	friend std::strong_ordering operator<=>(const Rational& l, const Rational& r) {   //крест-накрест
		return l.num * r.den <=> r.num * l.den;
	}
	friend bool operator==(const Rational& l, const Rational& r) {
		return l.num * r.den == r.num * l.den;
	}
};

int main() {
	Rational a(1, 2), b(2, 3), c(2, 4);
	std::print("{} {} {} {}\n", a < b, a <= b, a > b, a >= b);
	std::print("{} {}\n", a == c, a != c);
	return 0;
}
