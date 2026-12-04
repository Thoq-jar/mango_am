#include "mas.hpp"
#include "utils.hpp"
#include <charconv>
#include <limits>
#include <ranges>
#include <utility>

using namespace mpu;

std::optional<std::int64_t> mpu::mas::parse_value(std::string_view value) {
	if(value.starts_with('%')) {
		return find_register(value);
	}
	if(value == "null") {
		return 0;
	}

	const bool negative = value.starts_with('-');
	if(negative || value.starts_with('+')) {
		value.remove_prefix(1);
	}

	int base = 10;
	if(value.starts_with("0x") || value.starts_with("0X")) {
		base = 16;
	} else if(value.starts_with("0o") || value.starts_with("0O")) {
		base = 8;
	} else if(value.starts_with("0b") || value.starts_with("0B")) {
		base = 2;
	}
	if(base != 10) {
		value.remove_prefix(2);
	} else if(value.starts_with('0') && value.find_first_not_of('0') != std::string_view::npos) {
		return std::nullopt; // python rejects "010"
	}

	std::uint64_t magnitude = 0;
	const char *end = value.data() + value.size();
	const auto [pointer, error] = std::from_chars(value.data(), end, magnitude, base);
	if(error != std::errc{} || pointer != end) {
		return std::nullopt;
	}

	constexpr std::uint64_t maximum = std::numeric_limits<std::int64_t>::max();
	if(magnitude > maximum + (negative ? 1 : 0)) {
		return std::nullopt;
	}
	return static_cast<std::int64_t>(negative ? 0 - magnitude : magnitude);
}

std::optional<std::array<std::uint32_t, 3>> mpu::mas::parse_line(std::string_view line) {
	line = strip(line);
	const auto space = line.find(' ');
	if(space == std::string_view::npos) {
		return std::nullopt;
	}
	const auto operands = line.substr(space + 1);
	const auto comma = operands.find(',');
	if(comma == std::string_view::npos) {
		return std::nullopt;
	}

	const auto value_text = strip(operands.substr(0, comma));
	const auto register_text = strip(operands.substr(comma + 1));

	if(!register_text.starts_with('%') && register_text != "null") {
		return std::nullopt;
	}

	const auto opcode = find_opcode(line.substr(0, space));
	const auto register_value = parse_value(register_text);
	const auto value = parse_value(value_text);
	if(!opcode || !register_value || !value || !std::in_range<std::uint32_t>(*register_value) ||
	   !std::in_range<std::uint32_t>(*value)) {
		return std::nullopt;
	}

	return std::array{std::to_underlying(*opcode), static_cast<std::uint32_t>(*register_value),
	                  static_cast<std::uint32_t>(*value)};
}

std::optional<std::vector<std::uint32_t>> mpu::mas::compile(std::string_view source) {
	std::vector<std::uint32_t> rom(header.begin(), header.end());

	for(auto &&part : std::views::split(source, '\n')) {
		std::string_view line(part);
		if(line.ends_with('\r')) {
			line.remove_suffix(1);
		}
		if(line.empty() || line.starts_with('#')) {
			continue;
		}

		const auto instruction = parse_line(line);
		if(!instruction) {
			return std::nullopt;
		}
		rom.insert(rom.end(), instruction->begin(), instruction->end());
	}

	return rom;
}
