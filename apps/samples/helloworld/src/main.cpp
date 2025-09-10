#include <cxxopts.hpp>

#include <myproject.hpp>

int main(int argc, char *argv[])
{
	cxxopts::Options cli_options("helloworld", "Hello World");

	cli_options.add_options()("m,message", "Message", cxxopts::value<std::string>()->default_value("Hello World"));
	cli_options.add_options()("h,help", "Print help and exit");
	cxxopts::ParseResult cli_args = cli_options.parse(argc, argv);
	if (cli_args.count("help")) {
		std::cout << cli_options.help() << std::endl;
		exit(0);
	}

	const std::string message = cli_args["message"].as<std::string>();
	myproject::say(message);
	return 0;
}
