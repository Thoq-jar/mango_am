#include "utils.hpp"
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

static constexpr std::size_t word_byte_count = 4;

std::string mpu::read_text_file(const std::string &filePath) {
	std::ifstream inputFile(filePath);
	if(!inputFile) {
		throw std::runtime_error("cant open file: " + filePath);
	}

	return std::string(std::istreambuf_iterator<char>(inputFile), std::istreambuf_iterator<char>());
}

std::vector<std::uint32_t> mpu::read_word_file(const std::string &filePath) {
	std::ifstream inputFile(filePath, std::ios::binary | std::ios::ate);
	if(!inputFile) {
		throw std::runtime_error("cant open file: " + filePath);
	}

	std::streamsize fileSize = inputFile.tellg();
	inputFile.seekg(0, std::ios::beg);

	if(fileSize % word_byte_count != 0) {
		throw std::runtime_error("file size is not a multiple of 4: " + filePath);
	}

	std::vector<std::uint8_t> bytes(fileSize);
	if(!inputFile.read(reinterpret_cast<char *>(bytes.data()), fileSize)) {
		throw std::runtime_error("cant read file: " + filePath);
	}

	std::vector<std::uint32_t> words(bytes.size() / word_byte_count);
	for(std::size_t wordIndex = 0; wordIndex < words.size(); wordIndex++) {
		std::size_t offset = wordIndex * word_byte_count;
		words[wordIndex] = static_cast<std::uint32_t>(bytes[offset]) | static_cast<std::uint32_t>(bytes[offset + 1]) << 8 |
		    static_cast<std::uint32_t>(bytes[offset + 2]) << 16 | static_cast<std::uint32_t>(bytes[offset + 3]) << 24;
	}

	return words;
}

void mpu::write_word_file(const std::string &filePath, const std::vector<std::uint32_t> &words) {
	std::vector<std::uint8_t> bytes;
	bytes.reserve(words.size() * word_byte_count);
	for(const std::uint32_t word : words) {
		bytes.push_back(static_cast<std::uint8_t>(word));
		bytes.push_back(static_cast<std::uint8_t>(word >> 8));
		bytes.push_back(static_cast<std::uint8_t>(word >> 16));
		bytes.push_back(static_cast<std::uint8_t>(word >> 24));
	}

	std::ofstream outputFile(filePath, std::ios::binary | std::ios::trunc);
	if(!outputFile) {
		throw std::runtime_error("cant open file: " + filePath);
	}

	outputFile.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
	outputFile.close();
	if(!outputFile) {
		throw std::runtime_error("cant write file: " + filePath);
	}
}

mpu::Arguments mpu::parse_args(int argumentCount, char *argumentValues[], const std::set<std::string> &valueFlags) {
	Arguments arguments;
	bool flagsEnded = false;

	for(int index = 1; index < argumentCount; ++index) {
		std::string argument = argumentValues[index];

		if(!flagsEnded && argument == "--") {
			flagsEnded = true;
		} else if(!flagsEnded && argument.size() > 1 && argument[0] == '-') {
			std::string name = argument.substr(argument[1] == '-' ? 2 : 1);
			std::string value;
			std::size_t equalsPosition = name.find('=');
			if(equalsPosition != std::string::npos) {
				value = name.substr(equalsPosition + 1);
				name = name.substr(0, equalsPosition);
			} else if(valueFlags.contains(name)) {
				if(++index == argumentCount) {
					throw std::runtime_error("missing value for flag: " + argument);
				}
				value = argumentValues[index];
			}
			arguments.flags[name] = value;
		} else if(arguments.command.empty()) {
			arguments.command = argument;
		} else {
			arguments.positionals.push_back(argument);
		}
	}
	return arguments;
}
