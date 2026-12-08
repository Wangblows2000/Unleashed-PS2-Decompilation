#!/usr/bin/env python3
"""Prepare disc audio: PS2ROOT/ADX tree -> converted/disc/ADX (same relative paths/names).

usage: convert_audio.py GAME_ROOT ASSETS_DIR [--rate 32000] [--aix-rate R]
- 24 kHz mono ADX (voice/SFX, 11 MB total): copied byte-identical.
- 48 kHz stereo ADX (music): decoded and re-encoded as CRI ADX at --rate with ffmpeg, then given a CRI
  version-4 header carrying the original loop points rescaled to the new rate (start rounded down to a
  32-sample ADX frame, end scaled; loop bytes recomputed). Header layout taken from the originals:
  0x24 loop flag, 0x28 start sample, 0x2C start byte, 0x30 end sample, 0x34 end byte, data at offset+4.
- AIX (multi-layer stage music, 'AIXF': N segments x M layers of ADX, interleaved 'AIXP' blocks): copied
  byte-identical by default. --aix-rate R re-encodes them at R Hz (same policy as the ADX music): the whole
  file is decoded (vgmstream, all segments and layers), resampled once as one continuous signal with the loop
  segment appended for wrap-around context (no seams at segment boundaries), cut at the rescaled segment
  boundaries, each segment/layer re-encoded as ADX (ffmpeg) and re-muxed exactly like the originals: per
  segment one 40-byte v4 ADX header block per layer (sequence -1), data blocks alternating layers with a shared
  running sequence number, 50 ms of audio per block as in the originals (75 frames at 48 kHz -> 50 at 32 kHz),
  an 18-byte end frame per layer (sequence -2), 'AIXE' padding to 2048 bytes; header segment/layer tables
  rewritten (offset, size, samples, rate).
Outputs are regenerated when missing or when their sample rate differs from the requested one.
Writes converted/audio.csv.
"""
import csv, os, shutil, struct, subprocess, sys, tempfile, wave

FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')
VG = os.path.expanduser('~/src/vgmstream/build/cli/vgmstream-cli')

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

# ---------------- AIX ----------------
def aix_tables(b):
    nseg = struct.unpack_from('>H', b, 0x18)[0]
    segs = [list(struct.unpack_from('>iIii', b, 0x20 + 16 * i)) for i in range(nseg)]
    lay = 0x20 + 16 * nseg + 0x10
    layers = [(struct.unpack_from('>i', b, lay + 8 + 8 * i)[0], b[lay + 8 + 8 * i + 4]) for i in range(b[lay])]
    return segs, lay, layers

def aix_rate(path):
    b = open(path, 'rb').read(0x100)
    return aix_tables(b)[0][0][3] if b[:4] == b'AIXF' else None

def read_wav(p):
    import numpy as np
    with wave.open(p) as f:
        ch, n = f.getnchannels(), f.getnframes()
        return np.frombuffer(f.readframes(n), '<i2').reshape(-1, ch), f.getframerate()

def write_wav(p, x, rate):
    with wave.open(p, 'wb') as f:
        f.setnchannels(x.shape[1]); f.setsampwidth(2); f.setframerate(rate); f.writeframes(x.astype('<i2').tobytes())

def adx_frames(pcm, rate, tmp):
    """PCM (n, ch) -> ADX frame bytes (ceil(n/32) frames x 18*ch), encoded by ffmpeg like the ADX music."""
    w, o = os.path.join(tmp, 'seg.wav'), os.path.join(tmp, 'seg.adx')
    write_wav(w, pcm, rate)
    subprocess.run([FF, '-loglevel', 'error', '-y', '-i', w, '-c:a', 'adpcm_adx', '-f', 'adx', o], check=True)
    e = open(o, 'rb').read(); ds = struct.unpack_from('>H', e, 2)[0] + 4
    n = (len(pcm) + 31) // 32 * 18 * pcm.shape[1]
    assert e[ds + n:ds + n + 2] == b'\x80\x01', 'ffmpeg ADX: unexpected frame count'
    return e[ds:ds + n]

def aix_header40(ch, rate, samples):
    h = bytearray(40)
    struct.pack_into('>HHBBBBIIHBB', h, 0, 0x8000, 0x24, 3, 18, 4, ch, rate, samples, 500, 4, 0)
    h[0x22:0x28] = b'(c)CRI'          # 0x14: 0, 0x18: channel history (0 = what ffmpeg's encoder assumed)
    return bytes(h)

def aixp(layer, nl, seq, data):
    return b'AIXP' + struct.pack('>IBBhi', 8 + len(data), layer, nl, len(data), seq) + data

def aix_convert(src, dst, rate, tmp):
    import numpy as np
    b = open(src, 'rb').read()
    segs, lay, layers = aix_tables(b)
    r0 = segs[0][3]; nl = len(layers); chs = [c for _, c in layers]
    w = os.path.join(tmp, 'full.wav')
    subprocess.run([VG, '-i', '-o', w, src], check=True, capture_output=True)
    pcm, wr = read_wav(w)
    total = sum(s[2] for s in segs)
    if wr != r0 or pcm.shape[1] != sum(chs) or len(pcm) != total: raise RuntimeError(f'{src}: decode {pcm.shape} @ {wr}')
    ext = np.concatenate([pcm, pcm[total - segs[-1][2]:]]) if len(segs) > 1 else pcm   # loop wrap context
    write_wav(w, ext, r0)
    w2 = os.path.join(tmp, 'rs.wav')
    subprocess.run([FF, '-loglevel', 'error', '-y', '-i', w, '-ar', str(rate), '-c:a', 'pcm_s16le', '-f', 'wav', w2], check=True)
    out, _ = read_wav(w2)
    cum = [0]
    for s in segs: cum.append(cum[-1] + s[2])
    nb = [round(c * rate / r0) for c in cum]
    if len(out) < nb[-1]: raise RuntimeError(f'{src}: resampled {len(out)} < {nb[-1]}')
    F = max(1, round(75 * rate / r0))                 # frames per block: 50 ms as in the originals
    hdr = bytearray(b[:segs[0][0]]); body = bytearray(); seq = 0; pos = segs[0][0]
    for k, s in enumerate(segs):
        seg = bytearray(); n = nb[k + 1] - nb[k]; c0 = 0; data = []
        for l in range(nl):
            data.append(adx_frames(out[nb[k]:nb[k + 1], c0:c0 + chs[l]], rate, tmp)); c0 += chs[l]
            seg += aixp(l, nl, -1, aix_header40(chs[l], rate, n))
        nfr = (n + 31) // 32
        for r in range(0, nfr, F):
            for l in range(nl):
                fb = 18 * chs[l]; seg += aixp(l, nl, seq, data[l][r * fb:min(nfr, r + F) * fb])
            seq += 1
        for l in range(nl): seg += aixp(l, nl, -2, b'\x80\x01\x00\x0e' + bytes(14))
        padn = -len(seg) % 2048
        if padn < 16: padn += 2048
        seg += b'AIXE' + struct.pack('>I', padn - 8) + bytes(padn - 8)
        struct.pack_into('>iIii', hdr, 0x20 + 16 * k, pos, len(seg), n, rate)
        pos += len(seg); body += seg
    for i in range(nl): struct.pack_into('>i', hdr, lay + 8 + 8 * i, rate)
    with open(dst + '.tmp', 'wb') as f: f.write(hdr + body)
    os.replace(dst + '.tmp', dst)

def main(a):
    game, assets = a[0], a[1]
    rate = int(a[a.index('--rate') + 1]) if '--rate' in a else 32000
    aix_r = int(a[a.index('--aix-rate') + 1]) if '--aix-rate' in a else None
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
                    if not os.path.exists(dst) or parse(open(dst, 'rb').read(0x800))[2] != rate:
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
            elif aix_r and b[:4] == b'AIXF' and aix_rate(src) > aix_r:
                action = 're-encode'
                if not os.path.exists(dst) or aix_rate(dst) != aix_r:
                    with tempfile.TemporaryDirectory() as t: aix_convert(src, dst, aix_r, t)
            if action == 'copy' and (not os.path.exists(dst) or os.path.getsize(dst) != os.path.getsize(src)
                                     or (b[:4] == b'AIXF' and aix_rate(dst) != aix_rate(src))):
                shutil.copyfile(src, dst + '.tmp'); os.replace(dst + '.tmp', dst)
            rows.append([os.path.join('PS2ROOT/ADX', rel), os.path.join('converted/disc/ADX', rel), action, os.path.getsize(src), os.path.getsize(dst)])
    with open(os.path.join(assets, 'converted/audio.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['source', 'dest', 'action', 'src_bytes', 'dst_bytes']); w.writerows(rows)
    print('audio files %d, %.1f MB -> %.1f MB' % (len(rows), sum(r[3] for r in rows) / 1e6, sum(r[4] for r in rows) / 1e6))

if __name__ == '__main__':
    main(sys.argv[1:])
