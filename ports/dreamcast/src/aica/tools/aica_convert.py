#!/usr/bin/env python3
"""Build-time conversion of all game audio to AICA-native data (AICA workstream; no runtime decode/conversion).

usage: aica_convert.py GAME_ROOT ASSETS_DIR OUT_DIR [--jobs N] [--only se|adx|mov] [--tools DIR] [--rate R] [--disc DIR]
                       [--movie-rate R]
  GAME_ROOT   disc copy (PS2ROOT/ADX/**.ADX|AIX)
  ASSETS_DIR  ports/dreamcast/assets (manifest.csv + extracted/ : SE banks 'ps2_DTPK' inside ONEPS2.AFS containers)
  OUT_DIR     outputs: se/<sha1-16>.dat (one per unique bank; same size and layout as the original, SPU part
              pre-converted to AICA ADPCM blocks, see src/aica/tools/vag2aica.c), disc/ADX/<same path and name>
              (AST1 streams, src/aica/tools/adx2aica.c), aica_manifest.csv (one row per original instance)
  --tools     directory holding the host tools vag2aica and adx2aica (default OUT_DIR/../host)
  --disc DIR  disc tree root for the AST1 streams (default OUT_DIR/disc): DIR/ADX/<same path and name>
  --rate R    streams above R Hz are resampled to R (disc budget policy: 32000, as assets/tools/convert_audio.py;
              ffmpeg swr like there). Looping files are resampled as [0, loop_end) ++ [loop_start, +1 s) so the
              samples after the new loop end continue into the loop start (seam context); loop_end' =
              round(loop_end*R/rate), loop_start' = loop_end' - round((loop_end-loop_start)*R/rate). The original rate
              is stored in the AST header (src_rate) for time queries.
  --movie-rate R  rate of the movie audio streams (default 22050: the movie workstream's budget rate, = AICA OCT -1
              FNS 0, an exact AICA pitch)
Movies (--only mov): the audio stream (0xC0, one stereo 48 kHz ADX per SFD) of every PS2ROOT/PS2_MOV/**.SFD is
demultiplexed in memory (PES payload rules of assets/tools/sfd_demux.py), decoded by vgmstream-cli -i, shifted by
the audio-video start offset (first audio PTS - first video PTS; 0 in every game SFD), resampled to the movie rate
and cut/padded to round(samples * R / 48000) (timing preserved: sample k of the AST is at k / R s after video
frame 0), then encoded as a one-shot AST1 (src_rate 48000) to DISC/PS2_MOV/<dir>/<NAME>.AST, played by
src/aica/aica_movie.c. Table: OUT_DIR/aica_movies.csv (sizes vs the 22,050 Hz ADX of assets/tools/convert_movies.py).
Streams: vgmstream-cli -m gives loop points; vgmstream-cli -i decodes the whole file (all AIX segments/layers) to
PCM16; the AIX layer channel counts come from the AIXF header and are passed to adx2aica (-l) so the player keeps
per-layer volume control. A loop transition that does not converge, or any tool failure, is a coverage failure
(listed, exit status 1). Deterministic; outputs are regenerated only when missing or older than input/tool."""
import csv, hashlib, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

VG = os.path.expanduser('~/src/vgmstream/build/cli/vgmstream-cli')
_PORT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))


def own(*paths):
    """Remove the old outputs before they are written again: trees may share assets by hard links, and writing in place would change
    the other tree's file (perhaps while its disc is packed)."""
    for p in paths:
        if os.path.exists(p): os.remove(p)


def sidecar(out):
    """Conversion log of OUT (converter stdout/stderr + parameters; the up-to-date check reads it). Kept under
    assets/converted/aica/logs/, never next to OUT: OUT is usually in the disc tree, which make_gdi packs as is."""
    rel = os.path.relpath(os.path.abspath(out), _PORT)
    log = os.path.join(_PORT, 'assets', 'converted', 'aica', 'logs', rel + '.csv')
    os.makedirs(os.path.dirname(log), exist_ok=True)
    return log


def newer(out, *deps):
    return os.path.exists(out) and all(os.path.getmtime(out) >= os.path.getmtime(d) for d in deps)


def aix_layers(path):
    """channel count of each layer of an AIXF file (layer table after the segment table)"""
    b = open(path, 'rb').read(0x200)
    nseg = struct.unpack_from('>H', b, 0x18)[0]
    lay = 0x20 + 16 * nseg + 0x10
    return [b[lay + 8 + 8 * i + 4] for i in range(b[lay])]


def vg_meta(path):
    t = subprocess.run([VG, '-m', path], capture_output=True, text=True).stdout
    g = lambda k: (re.search(k + r':\s*(\d+)', t) or [None, None])[1]
    ls, le = g('loop start'), g('loop end')
    return dict(rate=int(g('sample rate') or 0), ch=int(g('channels') or 0), total=int(g('stream total samples') or 0),
                loop=(int(ls), int(le)) if ls is not None and le is not None else None)


FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')


def resample(tmp, rate, R, loop):
    """tmp WAV (PCM16) -> same file at R Hz; returns new (loop_start, loop_end) or None"""
    import wave
    import numpy as np
    with wave.open(tmp) as f:
        ch, n = f.getnchannels(), f.getnframes()
        x = np.frombuffer(f.readframes(n), np.int16).reshape(-1, ch)
    if loop:
        ls, le = loop
        x = np.concatenate([x[:le], x[ls:min(le, ls + rate)]])
    ext = tmp + '.ext.wav'
    with wave.open(ext, 'wb') as f:
        f.setnchannels(ch); f.setsampwidth(2); f.setframerate(rate); f.writeframes(x.tobytes())
    subprocess.run([FF, '-loglevel', 'error', '-y', '-i', ext, '-ar', str(R), '-c:a', 'pcm_s16le', '-f', 'wav', tmp], check=True)
    if not loop:
        return None
    le2 = int(round(loop[1] * R / rate)); ls2 = le2 - int(round((loop[1] - loop[0]) * R / rate))
    with wave.open(tmp) as f:
        y = f.readframes(le2)
    with wave.open(tmp, 'wb') as f:                      # cut at the new loop end
        f.setnchannels(ch); f.setsampwidth(2); f.setframerate(R); f.writeframes(y)
    return ls2, le2


def conv_stream(job):
    src, out, tmp, tool, R = job
    os.makedirs(os.path.dirname(out), exist_ok=True)
    m = vg_meta(src)
    layers = aix_layers(src) if open(src, 'rb').read(4) == b'AIXF' else [m['ch']]
    row = dict(path=src, out=out, rate=m['rate'], ch=m['ch'], layers='+'.join(map(str, layers)), total=m['total'],
               loop=int(m['loop'] is not None), ls=m['loop'][0] if m['loop'] else 0, le=m['loop'][1] if m['loop'] else 0,
               orig_bytes=os.path.getsize(src), status='ok', stored_ch='', trans='', snr='', bytes='', out_rate='', out_ls='', out_le='')
    want = 'target_rate=%d' % R
    if not newer(out, src, tool) or not os.path.exists(sidecar(out)) or want not in open(sidecar(out)).read():
        r = subprocess.run([VG, '-i', '-o', tmp, src], capture_output=True, text=True)
        if r.returncode:
            row['status'] = 'vgmstream failed'; return row
        lp = (row['ls'], row['le']) if row['loop'] else None
        if R and m['rate'] > R:
            lp = resample(tmp, m['rate'], R, lp)
        args = [tool, '-l', ','.join(map(str, layers)), '-s', str(m['rate']), tmp, out] + ([str(lp[0]), str(lp[1])] if lp else [])
        own(out, sidecar(out))
        r = subprocess.run(args, capture_output=True, text=True)
        open(sidecar(out), 'w').write(r.stdout + ('exit=%d\n' % r.returncode) + want + '\n' + r.stderr)
    log = open(sidecar(out)).read()
    f = log.splitlines()[0].split(',') if log and not log.startswith('exit') else []
    ex = int(re.search(r'exit=(\d+)', log).group(1))
    if len(f) >= 13:
        row.update(stored_ch=f[3], trans=f[9], snr=f[11], bytes=f[12], out_rate=f[4], out_ls=f[7], out_le=f[8])
    if ex == 3: row['status'] = 'loop transition did not converge'
    elif ex: row['status'] = 'adx2aica failed: ' + [l for l in log.strip().splitlines() if not l.startswith('target_rate')][-1]
    return row


def load_sfd_demux(assets):
    import importlib.util
    sp = importlib.util.spec_from_file_location('sfd_demux', os.path.join(assets, 'tools', 'sfd_demux.py'))
    m = importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
    return m


def pes_pts(b):
    """PTS (90 kHz) of an MPEG-1 PES packet body, or None"""
    i = 0
    while i < len(b) and b[i] == 0xFF: i += 1
    if i < len(b) and (b[i] & 0xC0) == 0x40: i += 2
    if i + 5 > len(b) or (b[i] >> 4) not in (2, 3): return None
    p = b[i:i + 5]
    return ((p[0] >> 1) & 7) << 30 | p[1] << 22 | (p[2] >> 1) << 15 | p[3] << 7 | p[4] >> 1


def sfd_audio(dmx, src, dst):
    """audio-only demux (stream 0xC0) of an SFD -> dst; returns (audio PTS0, video PTS0): the smallest PTS among the
    first 16 PTS-bearing packets of each stream (display order of the first GOP)"""
    d = open(src, 'rb').read()
    out, pts = bytearray(), {0xC0: [], 0xE0: []}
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
        body = d[i + 6:i + 6 + ln]
        if sid in pts and len(pts[sid]) < 16:
            t = pes_pts(body)
            if t is not None: pts[sid].append(t)
        if sid == 0xC0: out += dmx.pes_payload(body)
        i += 6 + ln
    open(dst, 'wb').write(out)
    return (min(pts[0xC0]) if pts[0xC0] else 0), (min(pts[0xE0]) if pts[0xE0] else 0)


def conv_movie(job):
    import wave
    import numpy as np
    src, out, tmp, tool, R, dmx, adx22 = job
    os.makedirs(os.path.dirname(out), exist_ok=True)
    row = dict(source=src, ast=out, status='ok', adx22_bytes=os.path.getsize(adx22) if os.path.exists(adx22) else '')
    want = 'movie_rate=%d' % R
    if not newer(out, src, tool) or not os.path.exists(sidecar(out)) or want not in open(sidecar(out)).read():
        apts, vpts = sfd_audio(dmx, src, tmp + '.adx')
        m = vg_meta(tmp + '.adx')
        r = subprocess.run([VG, '-i', '-o', tmp, tmp + '.adx'], capture_output=True, text=True)
        if r.returncode:
            row['status'] = 'vgmstream failed'; return row
        with wave.open(tmp) as f:
            ch, rate, nf = f.getnchannels(), f.getframerate(), f.getnframes()
            x = np.frombuffer(f.readframes(nf), np.int16).reshape(-1, ch)
        if nf != m['total'] or rate != m['rate']:
            row['status'] = 'decode length %d != header %d' % (nf, m['total']); return row
        s0 = int(round((apts - vpts) * rate / 90000))     # audio starts s0 samples after video frame 0
        if s0 > 0: x = np.concatenate([np.zeros((s0, ch), np.int16), x])
        elif s0 < 0: x = x[-s0:]
        n2 = int(round(len(x) * R / rate)) if rate != R else len(x)
        if rate != R:
            with wave.open(tmp + '.ext.wav', 'wb') as f:
                f.setnchannels(ch); f.setsampwidth(2); f.setframerate(rate); f.writeframes(x.tobytes())
            subprocess.run([FF, '-loglevel', 'error', '-y', '-i', tmp + '.ext.wav', '-ar', str(R), '-c:a', 'pcm_s16le', '-f', 'wav', tmp], check=True)
            with wave.open(tmp) as f:
                y = np.frombuffer(f.readframes(f.getnframes()), np.int16).reshape(-1, ch)
            y = y[:n2] if len(y) >= n2 else np.concatenate([y, np.zeros((n2 - len(y), ch), np.int16)])
        else:
            y = x
        with wave.open(tmp, 'wb') as f:
            f.setnchannels(ch); f.setsampwidth(2); f.setframerate(R); f.writeframes(np.ascontiguousarray(y).tobytes())
        own(out, sidecar(out))
        r = subprocess.run([tool, '-s', str(rate), tmp, out], capture_output=True, text=True)
        meta = 'orig_rate=%d orig_ch=%d orig_samples=%d audio_pts0=%d video_pts0=%d start_offset=%d out_samples=%d' % (
            rate, ch, nf, apts, vpts, s0, n2)
        open(sidecar(out), 'w').write(r.stdout + ('exit=%d\n' % r.returncode) + want + '\n' + meta + '\n' + r.stderr)
        for t in (tmp + '.adx', tmp + '.ext.wav'):
            if os.path.exists(t): os.remove(t)
    log = open(sidecar(out)).read()
    f = log.splitlines()[0].split(',') if log and not log.startswith('exit') else []
    if int(re.search(r'exit=(\d+)', log).group(1)) or len(f) < 13:
        row['status'] = 'adx2aica failed: ' + log.strip().splitlines()[-1]; return row
    for k, v in re.findall(r'(\w+)=(-?\d+)', re.search(r'orig_rate=.*', log).group(0)): row[k] = int(v)
    row.update(rate=int(f[4]), stored_ch=int(f[3]), snr=f[11], bytes=int(f[12]))
    return row


def conv_bank(job):
    src, out, tool = job
    if not newer(out, src, tool):
        own(out, out + '.log')
        r = subprocess.run([tool, '-k', '16', src, out], capture_output=True, text=True)
        open(out + '.log', 'w').write(r.stdout + r.stderr + 'exit=%d\n' % r.returncode)
    log = open(out + '.log').read()
    m = re.search(r'(\d+) blocks converted, (\d+) already converted, (\d+) blocks with filter > 4, SNR ([-\d.]+) dB', log)
    ok = 'exit=0' in log and m
    return dict(src=src, out=out, status='ok' if ok else 'failed: ' + log.strip().splitlines()[-1],
                blocks=m.group(1) if m else '', filt5=m.group(3) if m else '', snr=m.group(4) if m else '')


def main():
    a = sys.argv[1:]
    jobs = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 2
    only = a[a.index('--only') + 1] if '--only' in a else None
    pos = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or not a[i - 1].startswith('--'))]
    game, assets, out = pos[0], pos[1], os.path.abspath(pos[2])
    tools = a[a.index('--tools') + 1] if '--tools' in a else os.path.join(out, '..', 'host')
    R = int(a[a.index('--rate') + 1]) if '--rate' in a else 0
    disc = os.path.abspath(a[a.index('--disc') + 1]) if '--disc' in a else os.path.join(out, 'disc')
    MR = int(a[a.index('--movie-rate') + 1]) if '--movie-rate' in a else 22050
    rows, fails = [], []
    if only in (None, 'se'):
        inst, uniq = [], {}
        with open(os.path.join(assets, 'manifest.csv')) as f:
            for r in csv.DictReader(f):
                p = r['extracted_path']
                if r['signature_hex'] != '7073325f' or not re.search(r'/se_[^/]*\.dat$', p, re.I): continue
                fp = os.path.join(assets, p)
                d = open(fp, 'rb').read()
                if d[:8] != b'ps2_DTPK': continue
                h = hashlib.sha1(d).hexdigest()[:16]
                inst.append((r, fp, h)); uniq.setdefault(h, fp)
        os.makedirs(os.path.join(out, 'se'), exist_ok=True)
        with ThreadPoolExecutor(jobs) as ex:
            res = dict(zip(uniq, ex.map(conv_bank, [(fp, os.path.join(out, 'se', h + '.dat'), os.path.join(tools, 'vag2aica'))
                                                     for h, fp in uniq.items()])))
        spu = 0
        for h, r in res.items():
            if r['status'] != 'ok': fails.append('se %s (%s): %s' % (h, uniq[h], r['status']))
            d = open(uniq[h], 'rb').read(0x20)
            spu += struct.unpack_from('<I', d, 0x18)[0]
        for r, fp, h in inst:
            c = res[h]
            rows.append(dict(source=r['source'], afs_index=r['afs_index'], original_path=r['original_path'],
                             extracted_path=r['extracted_path'], format='ps2_dtpk', conversion='aica_adpcm_blocks (vag2aica -k 16)',
                             converted_path=os.path.relpath(c['out'], out), status=c['status'],
                             metadata='blocks=%s filter5=%s snr_db=%s sha1=%s' % (c['blocks'], c['filt5'], c['snr'], h)))
        print('SE banks: %d instances, %d unique, %d converted, %d failed; unique SPU-part bytes %d (AICA %d)' %
              (len(inst), len(uniq), sum(r['status'] == 'ok' for r in res.values()), sum(r['status'] != 'ok' for r in res.values()),
               spu, spu * 14 // 16))
    if only in (None, 'adx'):
        srcs = []
        for dp, dn, fn in os.walk(os.path.join(game, 'PS2ROOT', 'ADX')):
            dn.sort()
            srcs += [os.path.join(dp, f) for f in sorted(fn) if f.upper().endswith(('.ADX', '.AIX'))]
        os.makedirs(out, exist_ok=True)
        jl = [(s, os.path.join(disc, os.path.relpath(s, os.path.join(game, 'PS2ROOT'))), os.path.join(out, 'tmp%d_%d.wav' % (os.getpid(), i % jobs)),
               os.path.join(tools, 'adx2aica'), R) for i, s in enumerate(srcs)]
        # one temp WAV per worker slot: run slot-partitioned so two jobs never share a temp file
        res = [None] * len(jl)
        def slot(k):
            for i in range(k, len(jl), jobs): res[i] = conv_stream(jl[i])
        with ThreadPoolExecutor(jobs) as ex: list(ex.map(slot, range(jobs)))
        ob = ab = aram = 0
        for r in res:
            if r['status'] != 'ok': fails.append('stream %s: %s' % (r['path'], r['status']))
            ob += r['orig_bytes']; ab += int(r['bytes'] or 0)
            aram = max(aram, int(r['stored_ch'] or 0) * 24576)   # aica_ast.c ring: 6 x 4 KiB per stored channel
            rows.append(dict(source='disc', afs_index='', original_path=os.path.relpath(r['path'], game), extracted_path='',
                             format='cri_aix' if r['path'].upper().endswith('.AIX') else 'cri_adx', conversion='ast1 (adx2aica)',
                             converted_path=os.path.relpath(r['out'], out), status=r['status'],
                             metadata='rate=%s ch=%s layers=%s stored_ch=%s samples=%s loop=%s ls=%s le=%s out_rate=%s out_ls=%s out_le=%s trans=%s snr_db=%s bytes=%s orig_bytes=%s'
                             % (r['rate'], r['ch'], r['layers'], r['stored_ch'], r['total'], r['loop'], r['ls'], r['le'], r['out_rate'],
                                r['out_ls'], r['out_le'], r['trans'], r['snr'], r['bytes'], r['orig_bytes'])))
        print('streams: %d files, %d converted, %d failed; original %d bytes -> AST %d bytes (%.3f); largest ring %d bytes ARAM' %
              (len(res), sum(r['status'] == 'ok' for r in res), sum(r['status'] != 'ok' for r in res), ob, ab, ab / max(1, ob), aram))
        snrs = sorted(float(r['snr']) for r in res if r['snr'])
        if snrs: print('stream conversion SNR (AICA decode vs original decode): min %.2f median %.2f dB' % (snrs[0], snrs[len(snrs) // 2]))
    if only in (None, 'mov'):
        dmx = load_sfd_demux(assets)
        srcs = []
        for dp, dn, fn in os.walk(os.path.join(game, 'PS2ROOT', 'PS2_MOV')):
            dn.sort()
            srcs += [os.path.join(dp, f) for f in sorted(fn) if f.upper().endswith('.SFD')]
        os.makedirs(out, exist_ok=True)
        jl = []
        for i, s in enumerate(srcs):
            rel = os.path.relpath(s, os.path.join(game, 'PS2ROOT'))
            sub, name = os.path.basename(os.path.dirname(rel)), os.path.splitext(os.path.basename(rel))[0]
            jl.append((s, os.path.join(disc, os.path.splitext(rel)[0] + '.AST'), os.path.join(out, 'mtmp%d_%d.wav' % (os.getpid(), i % jobs)),
                       os.path.join(tools, 'adx2aica'), MR, dmx, os.path.join(assets, 'converted', 'movie', sub, name + '.ADX')))
        res = [None] * len(jl)
        def mslot(k):
            for i in range(k, len(jl), jobs): res[i] = conv_movie(jl[i])
        with ThreadPoolExecutor(jobs) as ex: list(ex.map(mslot, range(jobs)))
        cols = ['source', 'ast', 'status', 'orig_rate', 'orig_ch', 'orig_samples', 'audio_pts0', 'video_pts0', 'start_offset',
                'rate', 'out_samples', 'stored_ch', 'snr', 'bytes', 'adx22_bytes']
        own(os.path.join(out, 'aica_movies.csv'))
        with open(os.path.join(out, 'aica_movies.csv'), 'w', newline='') as f:
            w = csv.DictWriter(f, cols, extrasaction='ignore'); w.writeheader()
            for r in res: w.writerow(dict(r, source=os.path.relpath(r['source'], game), ast=os.path.relpath(r['ast'], disc)))
        ab = a22 = sec = 0
        for r in res:
            if r['status'] != 'ok': fails.append('movie %s: %s' % (r['source'], r['status'])); continue
            stale = os.path.splitext(r['ast'])[0] + '.ADX'   # earlier runtime-ADX movie audio: one path on the disc (AST)
            if os.path.exists(stale): os.remove(stale)
            if r['out_samples'] != int(round(r['orig_samples'] * r['rate'] / r['orig_rate'])) and not r['start_offset']:
                fails.append('movie %s: sample count %d' % (r['source'], r['out_samples']))
            ab += r['bytes']; a22 += int(r['adx22_bytes'] or 0); sec += r['orig_samples'] / r['orig_rate']
            rows.append(dict(source='disc', afs_index='', original_path=os.path.relpath(r['source'], game), extracted_path='',
                             format='sofdec_sfd_audio', conversion='ast1 one-shot (sfd 0xC0 -> adx2aica)',
                             converted_path=os.path.relpath(r['ast'], out), status=r['status'],
                             metadata='orig_rate=%d ch=%d samples=%d start_offset=%d rate=%d out_samples=%d stored_ch=%d snr_db=%s bytes=%d adx22_bytes=%s'
                             % (r['orig_rate'], r['orig_ch'], r['orig_samples'], r['start_offset'], r['rate'], r['out_samples'],
                                r['stored_ch'], r['snr'], r['bytes'], r['adx22_bytes'])))
        snrs = sorted(float(r['snr']) for r in res if r.get('snr'))
        print('movie audio: %d files, %d converted, %d failed; %.1f s; AST %d bytes vs 22,050 Hz ADX %d bytes (%+.1f%%); '
              'start offsets %s; SNR min %.2f median %.2f dB' % (len(res), sum(r['status'] == 'ok' for r in res),
              sum(r['status'] != 'ok' for r in res), sec, ab, a22, 100.0 * (ab - a22) / max(1, a22),
              sorted(set(r.get('start_offset', 0) for r in res)), snrs[0] if snrs else 0, snrs[len(snrs) // 2] if snrs else 0))
    for k in range(jobs):                                  # this process's per-slot temp WAVs (names carry the pid: two converts in one tree no longer share them)
        for t in ('tmp%d_%d.wav' % (os.getpid(), k), 'tmp%d_%d.wav.ext.wav' % (os.getpid(), k), 'mtmp%d_%d.wav' % (os.getpid(), k)):
            if os.path.exists(os.path.join(out, t)): os.remove(os.path.join(out, t))
    # one manifest for all classes: a partial run (--only) replaces only its own class's rows
    cls = lambda fmt: 'se' if fmt == 'ps2_dtpk' else 'mov' if fmt == 'sofdec_sfd_audio' else 'adx'
    mp = os.path.join(out, 'aica_manifest.csv')
    keep = [r for r in csv.DictReader(open(mp))] if only and os.path.exists(mp) else []
    keep = [r for r in keep if cls(r['format']) != only]
    own(mp)
    with open(mp, 'w', newline='') as f:
        w = csv.DictWriter(f, ['source', 'afs_index', 'original_path', 'extracted_path', 'format', 'conversion', 'converted_path', 'status', 'metadata'])
        w.writeheader(); w.writerows(keep + rows)
    for x in fails: print('AICA COVERAGE FAIL', x)
    sys.exit(1 if fails else 0)


main()
