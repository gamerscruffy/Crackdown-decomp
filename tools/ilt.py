"""Resolve incremental-link thunks (lis r11 / addi r11 / mtctr r11 / bctr) in prototype PEs.

usage: python -I tools/ilt.py <pe> 0xADDR...
Prints the real target of each thunk, or the address itself if it is not a thunk.
"""
import struct
import sys

BASE = 0x82000000


def resolve(data, va):
    o = va - BASE
    w = struct.unpack('>4I', data[o:o + 16])
    if (w[0] >> 26) != 15 or w[2] != 0x7D6903A6 or w[3] != 0x4E800420:
        return va
    hi = (w[0] & 0xFFFF) << 16
    lo = w[1] & 0xFFFF
    if lo & 0x8000:
        lo -= 0x10000
    return (hi + lo) & 0xFFFFFFFF


def main():
    data = open(sys.argv[1], 'rb').read()
    for a in sys.argv[2:]:
        va = int(a, 16)
        print('%08X -> %08X' % (va, resolve(data, va)))


if __name__ == '__main__':
    main()
