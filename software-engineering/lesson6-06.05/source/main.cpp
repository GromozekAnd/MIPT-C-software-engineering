
#include <iostream>
#include <string>

#include <boost/dll.hpp>

int main() {
	std::string name;

	while ((std::cout << "введите название файла библиотеки или exit : ") && std::cin >> name && name != "exit") {
		try {
			auto path = boost::dll::program_location().parent_path() / name;

			boost::dll::import_symbol < void() > (path, "test")();
		}
		catch (const std::exception& exception) {
			std::cerr << "main : " << exception.what() << '\n';
		}
	}

	return 0;
}
