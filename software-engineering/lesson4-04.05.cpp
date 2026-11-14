
// 04.05

template <int N>
struct Fibonacci {
	static_assert(N <= 46, "int overflow");  
	static const int value = Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template <>
struct Fibonacci<1> { static const int value = 1; };
template <>
struct Fibonacci<2> { static const int value = 1; };

template <int N>
constexpr int fib_v = Fibonacci<N>::value;

template <int N>
constexpr int fib_c = fib_c<N - 1> + fib_c<N - 2>;
template <>
constexpr int fib_c<1> = 1;
template <>
constexpr int fib_c<2> = 1;

static_assert(fib_v<1> == 1);
static_assert(fib_v<2> == 1);
static_assert(fib_v<10> == 55);
static_assert(fib_v<20> == 6765);
static_assert(fib_v<46> == 1836311903);
static_assert(fib_c<10> == 55);
static_assert(fib_c<20> == 6765);
static_assert(fib_c<46> == 1836311903);

int main() { return 0; }
