
// 03.08

#include <print>
#include <string>

class String {
	struct Data {
		std::string str;
		std::size_t refs = 1;
	};
	Data* data;

	void copy() {
		if (data->refs > 1) {
			--data->refs;
			data = new Data{data->str, 1};
		}
	}
public:
	String() : data(new Data{}) {}
	String(const std::string& s) : data(new Data{s, 1}) {}
	String(const String& other) : data(other.data) {
		++data->refs;
	}
	String& operator=(const String& other) {
		if (this != &other) {
			++other.data->refs;
			if (--data->refs == 0)
				delete data;
			data = other.data;
		}
		return *this;
	}
	~String() {
		if (--data->refs == 0)
			delete data;
	}

	std::string get() const { return data->str; }
	void set(const std::string& s) {
		copy();
		data->str = s;
	}
};

int main() {
	String a("hello");
	String b = a;
	b.set("world");
	std::print("{} {}\n", a.get(), b.get());

	String c;
	c = a;
	c.set("!!!");
	std::print("{} {}\n", a.get(), c.get());
	return 0;
}
