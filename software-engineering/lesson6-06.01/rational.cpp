
#include "rational.hpp"

Rational::Rational(int n, int d) : num(n), den(d) {}

std::strong_ordering Rational::compare(const Rational& r) const {
	return num * r.den <=> r.num * den;
}

std::strong_ordering operator<=>(const Rational& l, const Rational& r) {
	return l.num * r.den <=> r.num * l.den;
}

bool operator==(const Rational& l, const Rational& r) {
	return l.num * r.den == r.num * l.den;
}
