
module rational;

import std;

Rational::Rational(int n, int d) : num(n), den(d) {}

std::strong_ordering Rational::compare(const Rational& r) const {
	return num * r.den <=> r.num * den;
}
