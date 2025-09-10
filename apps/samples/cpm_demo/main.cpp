#include <cxxopts.hpp>
#include <iostream>

// Simple math functions for demonstration
int add(int a, int b)
{
	return a + b;
}

int multiply(int a, int b)
{
	return a * b;
}

int main(int argc, char *argv[])
{
	// Parse command line arguments using cxxopts
	cxxopts::Options options("CPM Demo", "Demonstrates CPM integration with cxxopts");

	options.add_options()("a,first", "First number", cxxopts::value<int>()->default_value("5"))(
		"b,second", "Second number", cxxopts::value<int>()->default_value("3"))(
		"o,operation", "Operation to perform",
		cxxopts::value<std::string>()->default_value("add"))("h,help", "Print help");

	try {
		auto result = options.parse(argc, argv);

		if (result.count("help")) {
			std::cout << options.help() << std::endl;
			return 0;
		}

		int a = result["first"].as<int>();
		int b = result["second"].as<int>();
		std::string operation = result["operation"].as<std::string>();

		int result_value;
		if (operation == "add") {
			result_value = add(a, b);
			std::cout << a << " + " << b << " = " << result_value << std::endl;
		} else if (operation == "multiply") {
			result_value = multiply(a, b);
			std::cout << a << " * " << b << " = " << result_value << std::endl;
		} else {
			std::cerr << "Unknown operation: " << operation << std::endl;
			return 1;
		}

	} catch (const cxxopts::exceptions::exception &e) {
		std::cerr << "Error parsing options: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}
