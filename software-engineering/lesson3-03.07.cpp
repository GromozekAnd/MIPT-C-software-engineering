
// 03.07

#include <iostream>
#include <print>

class Vector {
	std::size_t cap = 0;
	std::size_t sz = 0;
	double* data = nullptr;
public:
	std::size_t capacity() const { return cap; }
	std::size_t size() const { return sz; }
	bool empty() const { return sz == 0; }

	void push_back(double x) {
		if (sz == cap) {   //не хватает ячеек удваиваем как в 02.07
			std::size_t newcap = (cap == 0) ? 1 : cap * 2;
			double* b = new double[newcap];
			for (std::size_t i = 0; i < sz; ++i)
				b[i] = data[i];
			delete[] data;
			data = b;
			cap = newcap;
		}
		data[sz++] = x;
	}

	void clear() {
		sz = 0;
	}

	~Vector() { delete[] data; }
};

int main() {
	Vector v;
	double x;
	while (std::cin >> x)
		v.push_back(x);
	std::print("size = {}, capacity = {}\n", v.size(), v.capacity());
	v.clear();
	std::print("empty: {}\n", v.empty());
	return 0;
}
