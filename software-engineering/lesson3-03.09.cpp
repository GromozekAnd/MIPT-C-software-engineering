//03.09

#include <array>
#include <cstdint>
#include <iostream>
#include <sstream>

class IPv4 {
	std::array<std::uint8_t, 4> addr{0, 0, 0, 0};
public:
	IPv4& operator++() {
		for (int i = 3; i >= 0 && ++addr[i] == 0; --i);   //255->0, перенос в следующий байт
		return *this;
	}
	IPv4 operator++(int) {
		IPv4 t = *this;
		++(*this);
		return t;
	}
	IPv4& operator--() {
		for (int i = 3; i >= 0 && addr[i]-- == 0; --i);
		return *this;
	}
	IPv4 operator--(int) {
		IPv4 t = *this;
		--(*this);
		return t;
	}

	friend bool operator<(const IPv4& a, const IPv4& b) { return a.addr < b.addr; }
	friend bool operator<=(const IPv4& a, const IPv4& b) { return a.addr <= b.addr; }
	friend bool operator>(const IPv4& a, const IPv4& b) { return a.addr > b.addr; }
	friend bool operator>=(const IPv4& a, const IPv4& b) { return a.addr >= b.addr; }
	friend bool operator==(const IPv4& a, const IPv4& b) { return a.addr == b.addr; }
	friend bool operator!=(const IPv4& a, const IPv4& b) { return a.addr != b.addr; }

	friend std::istream& operator>>(std::istream& is, IPv4& ip) {
		std::string s;
		is >> s;
		std::stringstream ss(s);
		int a = 0, b = 0, c = 0, d = 0;
		char dot = '\0';
		ss >> a >> dot >> b >> dot >> c >> dot >> d;
		ip.addr = {static_cast<std::uint8_t>(a), static_cast<std::uint8_t>(b),
		           static_cast<std::uint8_t>(c), static_cast<std::uint8_t>(d)};
		return is;
	}
	friend std::ostream& operator<<(std::ostream& os, const IPv4& ip) {
		std::stringstream ss;
		ss << static_cast<int>(ip.addr[0]) << '.' << static_cast<int>(ip.addr[1])
		   << '.' << static_cast<int>(ip.addr[2]) << '.' << static_cast<int>(ip.addr[3]);
		return os << ss.str();
	}
};

int main() {
	IPv4 a, b;
	std::cin >> a >> b;
	std::cout << a << " " << b << "\n";
	if (a < b)
		std::cout << "a < b\n";
	++a;
	std::cout << a << "\n";
	b--;
	std::cout << b << "\n";
	return 0;
}
