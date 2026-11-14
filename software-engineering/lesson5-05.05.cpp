
// 05.05

#include <compare>
#include <print>

template <typename T>
class addable {
public:
	friend T operator+(T lhs, const T& rhs) { lhs += rhs; return lhs; } 
};

template <typename T>
class subtractable {
public:
	friend T operator-(T lhs, const T& rhs) { lhs -= rhs; return lhs; }
};

template <typename T>
class multipliable {
public:
	friend T operator*(T lhs, const T& rhs) { lhs *= rhs; return lhs; }
};

template <typename T>
class divisible {
public:
	friend T operator/(T lhs, const T& rhs) { lhs /= rhs; return lhs; }
};

template <typename T>
class incrementable {
public:
	friend T operator++(T& x, int) {
		T t(x);
		++x;
		return t;
	}
};

template <typename T>
class decrementable {
public:
	friend T operator--(T& x, int) {
		T t(x);
		--x;
		return t;
	}
};

template <typename T>
class Rational : public addable<Rational<T>>,
                 public subtractable<Rational<T>>,
                 public multipliable<Rational<T>>,
                 public divisible<Rational<T>>,
                 public incrementable<Rational<T>>,
                 public decrementable<Rational<T>> {
	T num, den;
public:
	Rational(T n, T d) : num(n), den(d) {}

	Rational& operator+=(const Rational& r) {
		num = num * r.den + r.num * den;
		den = den * r.den;
		return *this;
	}
	Rational& operator-=(const Rational& r) {
		num = num * r.den - r.num * den;
		den = den * r.den;
		return *this;
	}
	Rational& operator*=(const Rational& r) {
		num = num * r.num;
		den = den * r.den;
		return *this;
	}
	Rational& operator/=(const Rational& r) {
		num = num * r.den;
		den = den * r.num;
		return *this;
	}
	Rational& operator++() { num += den; return *this; }
	Rational& operator--() { num -= den; return *this; }

	friend auto operator<=>(const Rational& l, const Rational& r) {
		return l.num * r.den <=> r.num * l.den;
	}
	friend bool operator==(const Rational& l, const Rational& r) {
		return l.num * r.den == r.num * l.den;
	}
};

int main() {
	Rational<int> a(1, 2), b(1, 3);
	std::print("{}\n", (a + b) == Rational<int>(5, 6));
	std::print("{}\n", (a - b) == Rational<int>(1, 6));
	std::print("{}\n", (a * b) == Rational<int>(1, 6));
	std::print("{}\n", (a / b) == Rational<int>(3, 2));
	++a;
	a++;
	std::print("{}\n", a == Rational<int>(5, 2));
	--b;
	b--;
	std::print("{}\n", b == Rational<int>(-5, 3));
	return 0;
}
