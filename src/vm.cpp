#include "vm.hpp"
#include <algorithm>
#include <cstdlib>
#include <format>
#include <print>
#include <ranges>
#include <string_view>

namespace mpu::vm {

static constexpr std::string_view opcode_name(Opcode opcode) {
	switch(opcode) {
		using enum Opcode;

		case LOAD_IMMEDIATE:
			return "LOAD_IMMEDIATE";
		case ADD:
			return "ADD";
		case ADD_IMMEDIATE:
			return "ADD_IMMEDIATE";
		case SUBTRACT:
			return "SUBTRACT";
		case SUBTRACT_IMMEDIATE:
			return "SUBTRACT_IMMEDIATE";
		case MULTIPLY:
			return "MULTIPLY";
		case MULTIPLY_IMMEDIATE:
			return "MULTIPLY_IMMEDIATE";
		case DIVIDE:
			return "DIVIDE";
		case DIVIDE_IMMEDIATE:
			return "DIVIDE_IMMEDIATE";
		case OUT_CHAR:
			return "OUT_CHAR";
		case OUT_NUMBER:
			return "OUT_NUMBER";
		case HALT:
			return "HALT";
	}
	return "UNKNOWN";
}

Vm::Vm(std::vector<std::uint32_t> rom, bool disable_halt)
    : rom(rom), registers(register_count), memory(memory_size), disable_halt(disable_halt) {
	if(!rom_valid(this->rom)) {
		throw RomInvalidException("missing mango header or partial instruction");
	}
}

bool Vm::rom_valid(const std::vector<std::uint32_t> &rom) {
	if(rom.size() < header_size) {
		return false;
	}

	bool has_header = std::ranges::equal(rom | std::views::take(header_size), header);
	bool whole_instructions = (rom.size() - header_size) % opcode_length == 0;

	return has_header && whole_instructions;
}

void Vm::dump_rom(this const Vm &vm) {
	std::println("{}", vm.rom);
}

void Vm::dump_registers(this const Vm &vm) {
	std::println("{}", vm.registers);
}

void Vm::dump_mem(this const Vm &vm) {
	std::println("{}", vm.memory);
}

bool Vm::at_end(this const Vm &vm) {
	return vm.position >= vm.rom.size();
}

void Vm::print_asm(Opcode opcode, std::uint32_t destination, std::uint32_t source) {
	std::print("{} {}, {}", opcode_name(opcode), destination, source);
}

void Vm::advance(this Vm &vm) {
	vm.position += opcode_length;
}

Instruction Vm::decode(this Vm &vm) {
	if(vm.position + opcode_length > vm.rom.size()) {
		throw std::out_of_range("incomplete instruction");
	}

	auto opcode = vm.rom[vm.position];
	auto destination = vm.rom[vm.position + 1];
	auto source = vm.rom[vm.position + 2];

	if(!is_valid_opcode(opcode)) {
		throw InvalidInstructionException(std::format("opcode {} at {}", opcode, vm.position));
	}

	return std::tuple{static_cast<Opcode>(opcode), destination, source};
}

void Vm::evaluate(this Vm &vm, Opcode opcode, std::uint32_t destination, std::uint32_t source) {
	auto &target = vm.registers.at(destination);

	auto divide = [&](std::uint32_t divisor) {
		if(divisor == 0) {
			throw std::domain_error("division by zero");
		}
		target /= divisor;
	};

	switch(opcode) {
		using enum Opcode;

		case LOAD_IMMEDIATE:
			target = source;
			break;
		case ADD:
			target += vm.registers.at(source);
			break;
		case ADD_IMMEDIATE:
			target += source;
			break;
		case SUBTRACT:
			target -= vm.registers.at(source);
			break;
		case SUBTRACT_IMMEDIATE:
			target -= source;
			break;
		case MULTIPLY:
			target *= vm.registers.at(source);
			break;
		case MULTIPLY_IMMEDIATE:
			target *= source;
			break;
		case DIVIDE:
			divide(vm.registers.at(source));
			break;
		case DIVIDE_IMMEDIATE:
			divide(source);
			break;
		case OUT_CHAR:
			std::print("{}", static_cast<char>(target));
			break;
		case OUT_NUMBER:
			std::print("{}", target);
			break;
		case HALT:
			if(vm.disable_halt) {
				return;
			}
			std::exit(static_cast<int>(source));
	}
}

bool Vm::run(this Vm &vm) {
	while(!vm.at_end()) {
		auto [opcode, destination, source] = vm.decode();
		vm.evaluate(opcode, destination, source);
		vm.advance();
	}

	return true;
}

} // namespace mpu::vm
