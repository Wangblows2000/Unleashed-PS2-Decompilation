#!/usr/bin/env python3
"""Prepare disc audio: PS2ROOT/ADX tree -> converted/disc/ADX (same relative paths/names).

usage: convert_audio.py GAME_ROOT ASSETS_DIR [--rate 32000]
- 24 kHz mono ADX (voice/SFX, 11 MB total) and AIX (multi-layer stage music): copied byte-identical.
- 48 kHz stereo ADX (music): decoded and re-encoded as CRI ADX at --rate with ffmpeg, then given a CRI
  version-4 header carrying the original loop points rescaled to the new rate (start rounded down to a
  32-sample ADX frame, end scaled; loop bytes recomputed). Header layout taken from the originals:
  0x24 loop flag, 0x28 start sample, 0x2C start byte, 0x30 end sample, 0x34 end byte, data at offset+4.
Writes converted/audio.csv.
"""
import csv, os, shutil, struct, subprocess, sys, tempfile

FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')

def parse(b):
    off = struct.unpack_from('>H', b, 2)[0]
    ch, rate, samples = b[7], struct.unpack_from('>I', b, 8)[0], struct.unpack_from('>I', b, 12)[0]
    loop = None
    if b[0x12] == 4 and off >= 0x34 and struct.unpack_from('>I', b, 0x24)[0]:
        loop = struct.unpack_from('>I', b, 0x28)[0], struct.unpack_from('>I', b, 0x30)[0]
    return off + 4, ch, rate, samples, loop

def v4_header(ch, rate, samples, loop, data_start):
    h = bytearray(data_start)
    struct.pack_into('>HHBBBBIIHBB', h, 0, 0x8000, data_start - 4, 3, 18, 4, ch, rate, samples, 500, 4, 0)
    if loop:
        ls, le = loop
        struct.pack_into('>IIIIII', h, 0x20, 1, 1, ls, data_start + (ls // 32) * 18 * ch, le,
                         data_start + ((le + 31) // 32) * 18 * ch)
    h[data_start - 6:data_start] = b'(c)CRI'
    return bytes(h)

def main(a):
    game, assets = a[0], a[1]
    rate = int(a[a.index('--rate') + 1]) if '--rate' in a else 32000
    src_root = os.path.join(game, 'PS2ROOT', 'ADX'); dst_root = os.path.join(assets, 'converted/disc/ADX')
    rows = []
    for dp, dn, fn in sorted(os.walk(src_root)):
        for n in sorted(fn):
            src = os.path.join(dp, n); rel = os.path.relpath(src, src_root); dst = os.path.join(dst_root, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            b = open(src, 'rb').read(0x800)
            action = 'copy'
            if n.upper().endswith('.ADX') and b[:2] == b'\x80\x00':
                ds, ch, r0, smp, loop = parse(b)
                if r0 > rate:
                    action = 're-encode'
                    if not os.path.exists(dst):
                        with tempfile.TemporaryDirectory() as t:
                            o = os.path.join(t, 'o.adx')
                            subprocess.run([FF, '-loglevel', 'error', '-y', '-i', src, '-ar', str(rate), '-c:a', 'adpcm_adx', '-f', 'adx', o], check=True)
                            e = open(o, 'rb').read(); eds, ech, er, esmp, _ = parse(e)
                            nloop = None
                            if loop:
                                ls = (loop[0] * rate // r0) // 32 * 32
                                le = esmp if loop[1] >= smp else min(esmp, round(loop[1] * rate / r0))
                                nloop = (ls, le)
                            hdr = v4_header(ech, er, esmp, nloop, 0x120)
                            open(dst + '.tmp', 'wb').write(hdr + e[eds:])
                            os.replace(dst + '.tmp', dst)
            if action == 'copy' and not os.path.exists(dst): shutil.copyfile(src, dst)
            rows.append([os.path.join('PS2ROOT/ADX', rel), os.path.join('converted/disc/ADX', rel), action, os.path.getsize(src), os.path.getsize(dst)])
    with open(os.path.join(assets, 'converted/audio.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['source', 'dest', 'action', 'src_bytes', 'dst_bytes']); w.writerows(rows)
    print('audio files %d, %.1f MB -> %.1f MB' % (len(rows), sum(r[3] for r in rows) / 1e6, sum(r[4] for r in rows) / 1e6))

if __name__ == '__main__':
    main(sys.argv[1:])
