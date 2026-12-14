
// 04.07

#include <numeric>

template <int N, int D>
struct Frac {
	static const int num = N;
	static const int den = D;
};

template <typename A, typename B>
struct Sub {
	static const int n = A::num * B::den - B::num * A::den;
	static const int d = A::den * B::den;
	static const int g = std::gcd(n, d);
	typedef Frac<n / g, d / g> type;
};

template <typename A, typename B>
struct Div {
	static_assert(B::num != 0, "division by zero");
	static const int n = A::num * B::den;
	static const int d = A::den * B::num;
	static const int g = std::gcd(n, d);
	typedef Frac<n / g, d / g> type;
};

template <typename F>
struct Neg {
	typedef Frac<-F::num, F::den> type;
};

template <typename A, typename B>
struct Sum {   //сложение через вычитание
	typedef typename Sub<A, typename Neg<B>::type>::type type;
};

template <typename F>
struct Inv {
	typedef Frac<F::den, F::num> type;
};

template <typename A, typename B>
struct Mul {   //умножение через деление
	typedef typename Div<A, typename Inv<B>::type>::type type;
};

template <typename A, typename B>
using sum = typename Sum<A, B>::type;
template <typename A, typename B>
using sub = typename Sub<A, B>::type;
template <typename A, typename B>
using mul = typename Mul<A, B>::type;
template <typename A, typename B>
using div = typename Div<A, B>::type;

template <int A, int B, int C, int D>
constexpr auto operator-(Frac<A, B>, Frac<C, D>) {
	constexpr int n = A * D - C * B;
	constexpr int d = B * D;
	constexpr int g = std::gcd(n, d);
	return Frac<n / g, d / g>{};
}

template <int A, int B, int C, int D>
constexpr auto operator/(Frac<A, B>, Frac<C, D>) {
	static_assert(C != 0, "division by zero");
	constexpr int n = A * D;
	constexpr int d = B * C;
	constexpr int g = std::gcd(n, d);
	return Frac<n / g, d / g>{};
}

template <int A, int B, int C, int D>
constexpr auto operator+(Frac<A, B> a, Frac<C, D> b) {
	return a - Frac<-C, D>{};
}

template <int A, int B, int C, int D>
constexpr auto operator*(Frac<A, B> a, Frac<C, D> b) {
	return a / Frac<D, C>{};
}

static_assert(sum<Frac<1, 2>, Frac<1, 3>>::num == 5 && sum<Frac<1, 2>, Frac<1, 3>>::den == 6);
static_assert(sub<Frac<1, 2>, Frac<1, 3>>::num == 1 && sub<Frac<1, 2>, Frac<1, 3>>::den == 6);
static_assert(mul<Frac<2, 3>, Frac<3, 4>>::num == 1 && mul<Frac<2, 3>, Frac<3, 4>>::den == 2);
static_assert(div<Frac<1, 2>, Frac<3, 4>>::num == 2 && div<Frac<1, 2>, Frac<3, 4>>::den == 3);

constexpr Frac<1, 2> fa{};
constexpr Frac<1, 3> fb{};
constexpr auto fc = fa + fb;
constexpr auto fd = fa * fb;
static_assert(fc.num == 5 && fc.den == 6);
static_assert(fd.num == 1 && fd.den == 6);

int main() { return 0; }
