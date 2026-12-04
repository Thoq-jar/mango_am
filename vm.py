import sys
from typing import final

from opcodes import Opcode

header: list[int] = [ord('m'), ord('a'), ord('n'), ord('g'), ord('o')]
header_size: int = len(header)
op_len: int = 3
register_count: int = 16


@final
class RomInvalidException(Exception):
    pass


@final
class InvalidInstructionException(Exception):
    pass


@final
class Vm:
    def __init__(self, rom: list[int], disable_halt: bool = False):
        if not self.rom_valid(rom):
            raise RomInvalidException("Failed to parse rom!")

        self.rom = rom[header_size:]
        self.position: int = 0
        self.registers: list[int] = [0] * register_count
        self.memory: list[int] = [0] * 256 # 256 bytes or some shi'
        self.disable_halt = disable_halt

    def dump_rom(self):
        print(self.rom)

    def dump_registers(self):
        print(self.registers)

    def dump_mem(self):
        print(self.memory)

    @staticmethod
    def rom_valid(rom: list[int]) -> bool:
        """Checks for the header and that the program is made of whole instructions."""
        has_header = rom[:header_size] == header
        whole_instructions = (len(rom) - header_size) % op_len == 0
        return has_header and whole_instructions

    def at_end(self) -> bool:
        return self.position >= len(self.rom)

    def advance(self):
        self.position += op_len

    def decode(self) -> tuple[Opcode, int, int]:
        opcode, destination, source = self.rom[self.position:self.position + op_len]
        try:
            return Opcode(opcode), destination, source
        except ValueError as error:
            raise InvalidInstructionException(f"opcode {opcode} at {self.position}") from error

    def evaluate(self, opcode: Opcode, destination: int, source: int) -> None:
        match opcode:
            case Opcode.LOAD_IMMEDIATE:
                self.registers[destination] = source
            case Opcode.ADD:
                self.registers[destination] += self.registers[source]
            case Opcode.ADD_IMMEDIATE:
                self.registers[destination] += source
            case Opcode.SUBTRACT:
                self.registers[destination] -= self.registers[source]
            case Opcode.SUBTRACT_IMMEDIATE:
                self.registers[destination] -= source
            case Opcode.MULTIPLY:
                self.registers[destination] *= self.registers[source]
            case Opcode.MULTIPLY_IMMEDIATE:
                self.registers[destination] *= source
            case Opcode.DIVIDE:
                self.registers[destination] //= self.registers[source]
            case Opcode.DIVIDE_IMMEDIATE:
                self.registers[destination] //= source
            case Opcode.OUT_CHAR:
                print(chr(self.registers[destination]), end="")
            case Opcode.OUT_NUMBER:
                print(self.registers[destination], end="")
            case Opcode.HALT:
                if self.disable_halt:
                    return
                print(f"HALTing with code {source}")
                sys.exit(source)

    @staticmethod
    def print_asm(opcode: Opcode, destination: int, source: int) -> None:
        print(f"{opcode.name} {destination}, {source}")

    def run(self) -> bool:
        while not self.at_end():
            opcode, destination, source = self.decode()
            #self.print_asm(opcode, destination, source)
            self.evaluate(opcode, destination, source)
            self.advance()

        return True
