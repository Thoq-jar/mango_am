from enum import IntEnum


class Opcode(IntEnum):
    LOAD_IMMEDIATE = 1

    ADD = 10
    ADD_IMMEDIATE = 11
    SUBTRACT = 12
    SUBTRACT_IMMEDIATE = 13
    MULTIPLY = 14
    MULTIPLY_IMMEDIATE = 15
    DIVIDE = 16
    DIVIDE_IMMEDIATE = 17

    OUT_CHAR = 20
    OUT_NUMBER = 21

    HALT = 30
