#pragma once

#include "vm.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace mpu::mas {
using namespace mpu::vm;

inline constexpr auto OPCODE_MAP = std::to_array<std::pair<std::string_view, Opcode>>({
    {"li", Opcode::LOAD_IMMEDIATE},

    {"add", Opcode::ADD},
    {"addi", Opcode::ADD_IMMEDIATE},
    {"sub", Opcode::SUBTRACT},
    {"subi", Opcode::SUBTRACT_IMMEDIATE},
    {"mul", Opcode::MULTIPLY},
    {"muli", Opcode::MULTIPLY_IMMEDIATE},
    {"div", Opcode::DIVIDE},
    {"divi", Opcode::DIVIDE_IMMEDIATE},

    {"outc", Opcode::OUT_CHAR},
    {"outn", Opcode::OUT_NUMBER},

    {"halt", Opcode::HALT},
});

constexpr std::optional<Opcode> find_opcode(std::string_view mnemonic) {
	for(const auto &[name, opcode] : OPCODE_MAP) {
		if(name == mnemonic) {
			return opcode;
		}
	}
	return std::nullopt;
}

constexpr std::optional<std::uint32_t> find_register(std::string_view name) {
	if(name.size() != 3 || !name.starts_with("%r") || name[2] < 'a' || name[2] > 'q') {
		return std::nullopt;
	}
	return static_cast<std::uint32_t>(name[2] - 'a');
}

static_assert(find_register("%ra") == 0);
static_assert(find_register("%rq") == register_count - 1);
static_assert(!find_register("%rr"));

std::optional<std::int64_t> parse_value(std::string_view value);
std::optional<std::array<std::uint32_t, 3>> parse_line(std::string_view line);
std::optional<std::vector<std::uint32_t>> compile(std::string_view source);

}; // namespace mpu::mas
