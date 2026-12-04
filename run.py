import argparse
import struct
import sys

from vm import Vm


def main() -> int:
    parser = argparse.ArgumentParser(prog="Mango Processing Unit (Mango Abstract Machine implementation)")
    parser.add_argument("rom", type=str)
    args = parser.parse_args()

    if not args.rom:
        print("need rom file")
        return 1

    with open(args.rom, "rb") as rom:
        rom = rom.read()
        count = len(rom) // 4
        rom = list(struct.unpack(f"<{count}I", rom))

    vm = Vm(rom, disable_halt=True)
    vm.dump_rom()

    if not vm.run():
        print("Failed to run!")

    vm.dump_registers()

    return 0

if __name__ == "__main__":
    sys.exit(main())
