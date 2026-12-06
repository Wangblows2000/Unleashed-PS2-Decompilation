#!/usr/bin/env python3
"""Demultiplex a Sofdec SFD (MPEG-1 program stream) into its elementary streams, losslessly.

usage: sfd_demux.py IN.SFD OUT_PREFIX     -> OUT_PREFIX.m1v (stream 0xE0), OUT_PREFIX.adx (stream 0xC0)
MPEG-1 PES headers are stripped (stuffing 0xFF, STD buffer 01xx, PTS/DTS); payload bytes are concatenated.
"""
import struct, sys

def pes_payload(b):
    i = 0
    while i < len(b) and b[i] == 0xFF: i += 1
    if i < len(b) and (b[i] & 0xC0) == 0x40: i += 2
    if i >= len(b): return b''
    t = b[i] >> 4
    if t == 2: i += 5
    elif t == 3: i += 10
    elif b[i] == 0x0F: i += 1
    return b[i:]

def main(src, pre):
    d = open(src, 'rb').read()
    outs = {0xE0: bytearray(), 0xC0: bytearray()}
    i, n = 0, len(d)
    while i + 4 <= n:
        if d[i:i + 3] != b'\0\0\1':
            j = d.find(b'\0\0\1', i + 1)
            if j < 0: break
            i = j; continue
        sid = d[i + 3]
        if sid == 0xBA: i += 12; continue
        if sid == 0xB9: break
        if sid < 0xBB: i += 4; continue
        ln = struct.unpack_from('>H', d, i + 4)[0]
        if sid in outs: outs[sid] += pes_payload(d[i + 6:i + 6 + ln])
        i += 6 + ln
    open(pre + '.m1v', 'wb').write(outs[0xE0]); open(pre + '.adx', 'wb').write(outs[0xC0])
    print(f'{src}: video {len(outs[0xE0])} B, audio {len(outs[0xC0])} B')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
