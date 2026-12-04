#include "mas.hpp"
#include "utils.hpp"
#include "vm.hpp"
#include <exception>
#include <print>
#include <stdexcept>
#include <string>
#include <vector>

using namespace mpu;
using namespace mpu::vm;

static constexpr const char *usage = "usage: mpu <rom>\n       mpu as <source> [-o <output>]";

static int run(const std::string &romPath) {
	Vm vm(read_word_file(romPath));
	vm.run();
	return 0;
}

static int assemble(const Arguments &arguments) {
	if(arguments.positionals.size() != 1) {
		throw std::runtime_error(usage);
	}

	const std::string &sourcePath = arguments.positionals.front();
	auto outputFlag = arguments.flags.find("o");
	if(!sourcePath.ends_with(".mas")) {
		std::println("file must be .mas, got {}", sourcePath);
		return 1;
	}

	std::string outputPath =
	    outputFlag == arguments.flags.end() ? sourcePath.substr(0, sourcePath.size() - 4) + ".rom" : outputFlag->second;

	const auto rom = mas::compile(read_text_file(sourcePath));
	if(!rom.has_value()) {
		std::println("failed to compile");
		return 1;
	}

	write_word_file(outputPath, *rom);
	std::println("{} -> {}", sourcePath, outputPath);

	return 0;
}

int main(int argumentCount, char *argumentValues[]) {
	try {
		Arguments arguments = parse_args(argumentCount, argumentValues, {"o"});

		if(arguments.command == "as") {
			return assemble(arguments);
		}

		if(arguments.command.empty() || !arguments.positionals.empty()) {
			throw std::runtime_error(usage);
		}

		return run(arguments.command);
	} catch(const std::exception &error) {
		std::println(stderr, "error: {}", error.what());
		return 1;
	}
}
