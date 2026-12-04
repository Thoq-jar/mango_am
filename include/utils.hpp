#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace mpu {
struct Arguments {
	std::string command;
	std::vector<std::string> positionals;
	std::map<std::string, std::string> flags;
};

Arguments parse_args(int argumentCount, char *argumentValues[], const std::set<std::string> &valueFlags);

std::string read_text_file(const std::string &filePath);
std::vector<std::uint32_t> read_word_file(const std::string &filePath);
void write_word_file(const std::string &filePath, const std::vector<std::uint32_t> &words);

constexpr std::string_view strip(std::string_view text) {
	constexpr std::string_view whitespace = " \t\n\r\f\v";
	const auto first = text.find_first_not_of(whitespace);
	if(first == std::string_view::npos) {
		return {};
	}

	const auto last = text.find_last_not_of(whitespace);

	return text.substr(first, last - first + 1);
}

} // namespace mpu
