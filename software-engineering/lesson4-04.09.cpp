
// 04.09 

#include <type_traits>

template <typename T, typename... Queue>
struct Has;

template <typename T>
struct Has<T> {
	static const bool value = false;
};

template <typename T, typename Head, typename... Rest>   //непустая очередь, рекурсия по хвосту
struct Has<T, Head, Rest...> {
	static const bool value = std::is_same<T, Head>::value || Has<T, Rest...>::value;
};

template <typename T, typename... Queue>
constexpr bool has = Has<T, Queue...>::value;

static_assert(has<int, double, int, char>);
static_assert(has<char, char>);
static_assert(!has<float, double, int, char>);
static_assert(!has<int>);

int main() { return 0; }
