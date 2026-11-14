
// 04.08
#include <tuple>

template <typename... Types>
class Tuple {
	std::tuple<Types...> data;
public:
	constexpr Tuple(Types... args) : data{args...} {}

	template <std::size_t I>
	constexpr auto& get() const { return std::get<I>(data); }

	constexpr std::size_t size() const {
		return sizeof...(Types);
	}
};

constexpr Tuple<int, double, char> t(1, 2.5, 'a');
static_assert(t.get<0>() == 1);
static_assert(t.get<1>() == 2.5);
static_assert(t.get<2>() == 'a');
static_assert(t.size() == 3);

int main() { return 0; }
