
// 04.10

#include <type_traits>

template <typename T>
struct is_const {
	static const bool value = false;
};
template <typename T>
struct is_const<const T> {
	static const bool value = true;
};

template <typename T>
struct is_class {
	//int C::* существует только у классов, поэтому классу достается перегрузка с char,
	//остальному остается ellipsis с long, а sizeof это различает
	template <typename C>
	static char test(int C::*);
	template <typename C>
	static long test(...);
	static const bool value = sizeof(test<T>(0)) == sizeof(char);
};

template <typename T>
struct add_const {
	typedef const T type;
};
template <typename T>
struct remove_const {
	typedef T type;
};
template <typename T>
struct remove_const<const T> {
	typedef T type;
};

template <bool B, typename T, typename F>
struct conditional {
	typedef T type;
};
template <typename T, typename F>
struct conditional<false, T, F> {
	typedef F type;
};

template <typename T>
constexpr bool is_const_v = is_const<T>::value;
template <typename T>
constexpr bool is_class_v = is_class<T>::value;
template <typename T>
using add_const_t = typename add_const<T>::type;
template <typename T>
using remove_const_t = typename remove_const<T>::type;
template <bool B, typename T, typename F>
using conditional_t = typename conditional<B, T, F>::type;

struct S {};

static_assert(is_const_v<const int> && !is_const_v<int>);
static_assert(is_class_v<S> && !is_class_v<int>);
static_assert(std::is_same<add_const_t<int>, const int>::value);
static_assert(std::is_same<remove_const_t<const int>, int>::value);
static_assert(std::is_same<conditional_t<true, int, double>, int>::value);
static_assert(std::is_same<conditional_t<false, int, double>, double>::value);

int main() { return 0; }
