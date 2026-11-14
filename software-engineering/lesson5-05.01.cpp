
// 05.01

#include <print>
#include <string>

class Person {
public:
	std::string name;
	int age = 0;
	int grade = 0;
};

class Builder {
	Person* person;
public:
	Builder() : person(new Person) {}
	Builder& name(const std::string& n) { person->name = n; return *this; } 
	Builder& age(int a) { person->age = a; return *this; }
	Builder& grade(int g) { person->grade = g; return *this; }
	Person* get() { return person; }
};

int main() {
	Builder builder;
	auto person = builder.name("Ivan").age(25).grade(10).get();
	std::print("{} {} {}\n", person->name, person->age, person->grade);
	delete person;
	return 0;
}
