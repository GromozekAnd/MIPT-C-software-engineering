
export module rational;

import std;

export class Rational {
	int num, den;
public:
	Rational(int n, int d);

	int numerator() const { return num; }
	int denominator() const { return den; }
	double value() const { return static_cast<double>(num) / den; }

	std::strong_ordering compare(const Rational& r) const;

	friend std::strong_ordering operator<=>(const Rational& l, const Rational& r) {
		return l.num * r.den <=> r.num * l.den;
	}
	friend bool operator==(const Rational& l, const Rational& r) {
		return l.num * r.den == r.num * l.den;
	}
};
