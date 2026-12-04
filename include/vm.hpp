#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace mpu::vm {

static constexpr std::array<std::uint32_t, 5> header = {'m', 'a', 'n', 'g', 'o'};
static constexpr std::size_t header_size = header.size();
static constexpr std::size_t opcode_length = 3;
static constexpr std::size_t register_count = 17;
static constexpr std::size_t memory_size = 256;

#define OPCODE_LIST(X)                                                                                                 \
	X(LOAD_IMMEDIATE, 1)                                                                                               \
	X(ADD, 10)                                                                                                         \
	X(ADD_IMMEDIATE, 11)                                                                                               \
	X(SUBTRACT, 12)                                                                                                    \
	X(SUBTRACT_IMMEDIATE, 13)                                                                                          \
	X(MULTIPLY, 14)                                                                                                    \
	X(MULTIPLY_IMMEDIATE, 15)                                                                                          \
	X(DIVIDE, 16)                                                                                                      \
	X(DIVIDE_IMMEDIATE, 17)                                                                                            \
	X(OUT_CHAR, 20)                                                                                                    \
	X(OUT_NUMBER, 21)                                                                                                  \
	X(HALT, 30)

enum class Opcode : std::uint32_t {
#define DEFINE_ENUMERATOR(name, value) name = value,
	OPCODE_LIST(DEFINE_ENUMERATOR)
#undef DEFINE_ENUMERATOR
};

constexpr bool is_valid_opcode(std::uint32_t value) {
	switch(value) {
#define DEFINE_CASE(name, number) case number:
		OPCODE_LIST(DEFINE_CASE)
#undef DEFINE_CASE
		return true;
		default:
			return false;
	}
}

using Instruction = std::tuple<Opcode, std::uint32_t, std::uint32_t>;

class RomInvalidException : public std::runtime_error {
	using std::runtime_error::runtime_error;
};

class InvalidInstructionException : public std::runtime_error {
	using std::runtime_error::runtime_error;
};

class Vm final {
	std::vector<std::uint32_t> rom;
	std::vector<std::uint32_t> registers;
	std::vector<std::uint32_t> memory;

	std::size_t position = header_size;
	bool disable_halt = false;

	Instruction decode(this Vm &vm);
	void advance(this Vm &vm);
	void evaluate(this Vm &vm, Opcode opcode, std::uint32_t destination, std::uint32_t source);
	void print_asm(Opcode opcode, std::uint32_t destination, std::uint32_t source);
	bool at_end(this const Vm &vm);

  public:
	Vm(std::vector<std::uint32_t> rom, bool disable_halt);
	Vm(std::vector<std::uint32_t> rom) : Vm(rom, false) {}
	~Vm() {}
	bool run(this Vm &vm);
	void dump_rom(this const Vm &vm);
	void dump_registers(this const Vm &vm);
	void dump_mem(this const Vm &vm);
	/// Checks for the header and that the program is made of whole instructions.
	static bool rom_valid(const std::vector<std::uint32_t> &rom);
};

}; // namespace mpu::vm
