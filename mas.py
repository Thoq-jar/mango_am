import argparse
import struct
import sys
from string import ascii_lowercase

from opcodes import Opcode

header: list[int] = [ord('m'), ord('a'), ord('n'), ord('g'), ord('o')]

OPCODE_MAP: dict[str, int] = {
    "li": Opcode.LOAD_IMMEDIATE.value,

    "add": Opcode.ADD.value,
    "addi": Opcode.ADD_IMMEDIATE.value,
    "sub": Opcode.SUBTRACT.value,
    "subi": Opcode.SUBTRACT_IMMEDIATE.value,
    "mul": Opcode.MULTIPLY.value,
    "muli": Opcode.MULTIPLY_IMMEDIATE.value,
    "div": Opcode.DIVIDE.value,
    "divi": Opcode.DIVIDE_IMMEDIATE.value,

    "outc": Opcode.OUT_CHAR.value,
    "outn": Opcode.OUT_NUMBER.value,

    "halt": Opcode.HALT.value,
}

REGISTER_MAP: dict[str, int] = {
    f"%r{letter}": number for number, letter in enumerate(ascii_lowercase[:17])
}

def parse_value(value: str) -> int:
    if value.startswith("%"):
        return REGISTER_MAP[value]
    if value == "null":
        return 0x00
    return int(value, 0)


def parse_line(line: str) -> list[int]:
    opcode, operands = line.strip().split(" ", 1)
    value_text, register_text = (operand.strip() for operand in operands.split(","))

    return [OPCODE_MAP[opcode], parse_value(register_text), parse_value(value_text)]

def compile(source: str) -> list[int]:
    rom: list[int] = []

    lines = source.splitlines()
    for line in lines:
        if line.startswith("#") or not line:
            continue

        rom += parse_line(line)

    return rom

def main() -> int:
    parser = argparse.ArgumentParser(prog="Mango Assembler")
    parser.add_argument("file", type=str)
    parser.add_argument("-o", type=str, required=False)
    parser.add_argument("--debug", action="store_true", required=False)
    args = parser.parse_args()

    output = args.file + ".rom" if not args.o else args.o

    if not args.file:
        print("must use file")
        return 1

    with open(args.file, "r") as source:
        source = source.read()

    rom = compile(source)
    if args.debug:
        print(rom)

    with open(output, "wb") as binary:
        prog = header + rom
        packed_data = struct.pack(f"<{len(prog)}I", *prog)
        binary.write(packed_data)

    return 0

if __name__ == "__main__":
    sys.exit(main())
