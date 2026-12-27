"""The hidden lists of a stage as the bytes src/platform/dc_hidden.c reads (its head comment has the format)."""
import struct, zlib

def table(stage, models, recs):
    """stage: the number in the models' names; models: [(code, vertex lists)], codes ascending; recs: [(box (x, y, z), cells (64 bits), hidden {model: bits, or None: the whole model}, hiders [models])] -> bytes, or None: too large"""
    blob, at = b'', {}
    def put(x):
        nonlocal blob
        if x not in at: at[x] = len(blob); blob += x
        return at[x]
    out = []
    for box, cells, hid, on in recs:
        h = [bytes([m, 255]) if v is None else bytes([m, len(b := v.to_bytes(8, 'little').rstrip(b'\0'))]) + b for m, v in sorted(hid.items())]
        x, y, z = (v + 512 for v in box)
        if not all(0 <= v < 1024 for v in (x, y, z)): continue
        out.append((x << 20 | y << 10 | z, cells, put(bytes([len(h)]) + b''.join(h)), put(bytes([len(on)] + sorted(on)))))
    if len(blob) > 0xFFFF: return None
    b = b''.join(struct.pack('<2H', *m) for m in models) + b''.join(struct.pack('<IQ2H', *r) for r in sorted(out)) + blob
    b += bytes(-len(b) % 16)
    return struct.pack('<4sI2HI', b'HID1', zlib.crc32(b), len(models), len(out), 16 + len(b) | stage << 20) + b
