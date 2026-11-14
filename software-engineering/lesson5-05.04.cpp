// 05.04 ( 05 .13 )

#include <print>

class Walk {
public:
	void algorithm() { std::print("идем пешком\n"); }
};

class Ride {
public:
	void algorithm() { std::print("едем верхом\n"); }
};

template <typename S>
class Entity : public S {
public:
	void run() { S::algorithm(); }
};

int main() {
	Entity<Walk> a;
	a.run();
	Entity<Ride> b;
	b.run();
	return 0;
}
