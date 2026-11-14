
// 05.02

#include <print>

class Entity {
public:
	virtual void test() = 0;
	virtual ~Entity() = default;
};

class Impl : public virtual Entity {
public:
	void test() override { std::print("impl\n"); }
};

template <typename T>
class Decorator : public virtual Entity, public T {
public:
	void test() override {
		std::print("decor ");
		T::test();
	}
};

int main() {
	Decorator<Impl> d;
	d.test();
	Decorator<Decorator<Impl>> dd;
	dd.test();
	return 0;
}
