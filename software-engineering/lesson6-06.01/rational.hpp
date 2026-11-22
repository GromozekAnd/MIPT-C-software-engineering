
#pragma once

#include <algorithm>
#include <compare>
#include <format>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <ranges>
#include <string>
#include <vector>

class Rational {
	int num, den;
public:
	Rational(int n, int d);

	int numerator() const { return num; }
	int denominator() const { return den; }
	double value() const { return static_cast<double>(num) / den; }

	std::strong_ordering compare(const Rational& r) const;

	friend std::strong_ordering operator<=>(const Rational& l, const Rational& r);
	friend bool operator==(const Rational& l, const Rational& r);
};
