
#include <print>

extern "C" [[gnu::visibility("default")]] void test()
{
	std::print("test_v2\n");
}
