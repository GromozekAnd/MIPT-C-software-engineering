
// 04.06

#include <array>
#include <print>

consteval double piCalc(double epsilon) {
	double pi4 = 0.0;
	double term = 1.0;
	double denom = 1.0;
	int sign = 1;
	while (term >= epsilon) {
		pi4 += sign * term;
		denom += 2.0;
		term = 1.0 / denom;
		sign = -sign;
	}
	return pi4 * 4.0;
}

consteval double eCalc(double epsilon) {
	double e = 1.0;
	double t = 1.0;
	int k = 1;
	while (t >= epsilon) {
		t /= static_cast<double>(k);
		e += t;
		++k;
	}
	return e;
}

constexpr std::array<double, 3> eps{1e-2, 1e-3, 1e-4};
constexpr std::array<double, 3> pis{piCalc(eps[0]), piCalc(eps[1]), piCalc(eps[2])};
constexpr std::array<double, 3> es{eCalc(eps[0]), eCalc(eps[1]), eCalc(eps[2])};

static_assert(piCalc(1e-4) > 3.141 && piCalc(1e-4) < 3.142);
static_assert(eCalc(1e-4) > 2.718 && eCalc(1e-4) < 2.719);

int main() {
	for (double p : pis)
		std::print("pi ~ {}\n", p);
	for (double e : es)
		std::print("e ~ {}\n", e);
	return 0;
}
