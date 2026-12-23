"""build_dc_afs.py leaf converter (--plugin src/aica/tools/afs_plugin_aica.py): SE banks (se_*.dat, 'ps2_DTPK') ->
the same bank with its SPU part pre-converted to AICA ADPCM blocks (src/aica/tools/vag2aica.c, beam K=16). Same size
and layout, so container offsets and every IOP-side byte stay identical; the game loads it through its unchanged
SNDF calls and src/aica/aica_sd.c only copies the blocks (no runtime conversion; an unconverted bank plays as silence
and logs 'AICA MISS'). Uses OUT/se/<sha1-16>.dat from aica_convert.py when present, else runs vag2aica.
Env: AICA_VAG2AICA (default build/host/vag2aica), AICA_CONV_DIR (default assets/converted/aica).

SPLIT (after the cached conversion, every build): the wave data leaves the AFS. The SPU part [spu_off, spu_off +
spu_len) of every converted bank goes to the disc pack SEBANK.BIN (one copy per distinct part, PACK below); in the
leaf, bytes [iop, total) become a 32-byte stub at the end of the IOP part (in the zero padding before the SPU part,
>= 128 bytes in all 60 banks) followed by zeros, and [iop + 32, total) is a skip range: the AFS reader never writes
it (docs/AICA.md "SE bank pack"). Size, header and IOP part are unchanged, so the game's allocations, container
offsets and every byte it reads stay the same; src/aica/sndf.c recognises the bank at its IOP-part SetDma, then
serves the SPU chunk transfers (SetDma + rSdVoiceTrans) from the pack straight into sound RAM.
  stub = 'DCSB', u32 spu_off, u32 spu_len, u32 version 1, u8 key[16] (SHA-1 of the SPU part, first 16 bytes)
  SEBANK.BIN = 'DCSP', u32 version 1, u32 n, u32 header bytes (16 + 32 n), then n x {key[16], u32 off, u32 len,
  u32 0, u32 0} sorted by key; each part at a 2048-aligned offset, in load order (whole sectors: GD-ROM DMA into the bounce buffer).
  Parts are kept content-addressed in CONV/sebank/<key>.spu between the AFS workers and PACK."""
import hashlib, os, struct, subprocess, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
TOOL = os.environ.get('AICA_VAG2AICA', os.path.join(PORT, 'build', 'host', 'vag2aica'))
CONV = os.environ.get('AICA_CONV_DIR', os.path.join(PORT, 'assets', 'converted', 'aica'))


def se_bank(data, name):
    base = os.path.basename(name).lower()
    if not (base.startswith('se_') and data[:8] == b'ps2_DTPK'):
        return None
    pre = os.path.join(CONV, 'se', hashlib.sha1(data).hexdigest()[:16] + '.dat')
    if os.path.exists(pre):
        out = open(pre, 'rb').read()
    else:
        with tempfile.TemporaryDirectory() as td:
            i, o = os.path.join(td, 'in.dat'), os.path.join(td, 'out.dat')
            open(i, 'wb').write(data)
            subprocess.run([TOOL, '-k', '16', i, o], check=True, capture_output=True)
            out = open(o, 'rb').read()
    if len(out) != len(data):
        raise RuntimeError('vag2aica changed the size of ' + name)
    return out


# cache tag: the encoder sources (build/host/vag2aica, Makefile) and this file, so an encoder change reconverts the
# banks instead of serving the leaf cache's older conversion
_SRC = hashlib.sha1(b''.join(open(os.path.join(PORT, f), 'rb').read() for f in (
    'src/aica/tools/vag2aica.c', 'src/aica/vag_adpcm.c', 'src/aica/vag_adpcm.h', 'src/aica/tools/afs_plugin_aica.py'))).hexdigest()[:8]
CONVERTERS = {'.dat': ('aica-se-v1-' + _SRC, se_bank)}

STORE = os.path.join(CONV, 'sebank')
PACK_NAME = 'SEBANK.BIN'
STUB = struct.Struct('<4sIII16s')               # 32 bytes


def _put(path, data):
    if os.path.exists(path) and os.path.getsize(path) == len(data): return
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path + '.%d.tmp' % os.getpid(), 'wb').write(data)
    os.replace(path + '.%d.tmp' % os.getpid(), path)


def se_split(leaf, name):
    """converted bank -> (stub leaf, key, [(off, len)] skip ranges in the leaf), or None for any other .dat"""
    base = os.path.basename(name).lower()
    if not (base.startswith('se_') and leaf[:8] == b'ps2_DTPK') or len(leaf) < 0x20:
        return None
    tot, iop, _, spu, off = struct.unpack_from('<IIIII', leaf, 0xC)
    if tot != len(leaf) or iop < 0x20 or iop % 4 or off < iop + STUB.size or off + spu > tot or spu % 16:
        raise RuntimeError('SE bank %s: unexpected layout total %#x iop %#x spu %#x+%#x' % (name, tot, iop, off, spu))
    if any(leaf[iop:off]) or any(leaf[off + spu:]):
        raise RuntimeError('SE bank %s: non-zero bytes outside the IOP and SPU parts' % name)
    part = leaf[off:off + spu]
    key = hashlib.sha1(part).digest()[:16]
    _put(os.path.join(STORE, key.hex() + '.spu'), part)
    out = leaf[:iop] + STUB.pack(b'DCSB', off, spu, 1, key) + bytes(tot - iop - STUB.size)
    return out, key, [(iop + STUB.size, tot - iop - STUB.size)]


def se_pack(keys, out_dir):
    """SEBANK.BIN in out_dir (next to ONEPS2.AFS) from exactly the keys the AFS stubs reference;
    index sorted by key (binary search), parts in the order of `keys` = the order a load asks for them (no seek between them)"""
    hb = 16 + 32 * len(keys)
    pos, index, parts = (hb + 2047) & ~2047, [], []
    for k in keys:
        d = open(os.path.join(STORE, k.hex() + '.spu'), 'rb').read()
        if hashlib.sha1(d).digest()[:16] != k:
            raise RuntimeError('SE pack store: %s.spu does not match its key' % k.hex())
        index.append(k + struct.pack('<IIII', pos, len(d), 0, 0)); parts.append((pos, d))
        pos = (pos + len(d) + 2047) & ~2047
    path = os.path.join(out_dir, PACK_NAME)
    with open(path + '.tmp', 'wb') as g:
        g.write(b'DCSP' + struct.pack('<III', 1, len(keys), hb) + b''.join(sorted(index)))
        for o, d in parts:
            g.seek(o); g.write(d)
        g.truncate(pos)
    os.replace(path + '.tmp', path)
    print('%s: %d SE bank wave parts, %.2f MB' % (path, len(keys), pos / 1e6))


SPLIT = {'.dat': se_split}
PACK = se_pack
