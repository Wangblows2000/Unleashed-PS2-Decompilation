#!/usr/bin/env python3
"""Development stand-ins for the movies (MOVIES=0 GDIs omit the real PS2_MOV/, Makefile): one video-only
<NAME>.M1V per SFD with the frame rate and playback length of the real conversion, so the original movie code
(MAttract logos, cutscenes) runs its normal timing instead of failing on a missing file.

usage: make_dummy_movies.py GAME_ROOT ASSETS_DIR OUT_DIR
Input: ASSETS_DIR/sfd_inventory.csv (every SFD) and the original SFDs under GAME_ROOT (read only).
Output: OUT_DIR/disc/PS2_MOV/{MOVIE1,MOVIE2}/NAME.M1V (merged onto the dev disc by make_gdi.py --overlay OUT_DIR/disc) and
OUT_DIR/dummy_movies.csv (the parameters of every file; also the cache: an entry whose SFD size/mtime, version
and output size are unchanged is not re-encoded).
Length: the real movie (assets/tools/convert_movies.py video + AICA movie audio) ends when both its video and its
audio have ended (src/movie/dc_movie.c PLAYEND), so a dummy has max(video pictures, ceil(audio seconds x fps))
pictures. The video picture count is that of the SFD's video stream (= the real conversion's, which re-encodes
every decoded picture; checked for all 58 SFDs), the rate is its sequence-header rate (29.97 or 30 fps).
Format as the real conversion: MPEG-1, 320x176, GOP 30, no B-frames (src/movie/m1v_dec.c). No .AST: the player
runs video-only on the SH-4 timer (dc_movie.c clock_us source 2). The sequence header is followed by the user data
"DCMV:video-only" (MPEG-1 user_data_start_code 0x1B2, ignored by other decoders): the player then does not log the
missing .AST as a miss (src/movie/dc_mwsfd.c), real conversions without their .AST still do.
Picture: solid dark blue-grey (Y 40, U 150, V 118) with a lighter 8-line bar along the bottom whose length is the
playback position (bar = whole width on the last picture), so a screenshot tells a playing dummy (bar grows)
from a hang (bar frozen) and from a black screen."""
import csv, math, os, struct, subprocess, sys

FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')
W, H = 320, 176
VERSION = 'dummy2'            # bump when the picture, encoder settings or marker change (re-encodes everything)
MARK = b'\0\0\1\xb2DCMV:video-only'   # user data after the sequence header
Y0, U0, V0, YBAR, BAR = 40, 150, 118, 120, 8
RATES = {4: ('30000/1001', 30000 / 1001), 5: ('30', 30.0)}   # MPEG-1 frame_rate_code -> ffmpeg rate, fps

def pes_payload(b):            # as assets/tools/sfd_demux.py
    i = 0
    while i < len(b) and b[i] == 0xFF: i += 1
    if i < len(b) and (b[i] & 0xC0) == 0x40: i += 2
    if i >= len(b): return b''
    t = b[i] >> 4
    if t == 2: i += 5
    elif t == 3: i += 10
    elif b[i] == 0x0F: i += 1
    return b[i:]

def sfd_video(path):
    """-> (pictures, frame_rate_code) of the SFD's MPEG-1 video stream (0xE0)"""
    d = open(path, 'rb').read()
    v = bytearray(); i, n = 0, len(d)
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
        if sid == 0xE0: v += pes_payload(d[i + 6:i + 6 + ln])
        i += 6 + ln
    s = v.find(b'\0\0\1\xb3')
    if s < 0: sys.exit(f'make_dummy_movies: {path}: no MPEG-1 sequence header')
    return v.count(b'\0\0\1\0'), v[s + 7] & 15

def encode(dst, n, rate):
    """n pictures of the dummy picture -> dst (MPEG-1 elementary stream)"""
    top = bytes([Y0]) * (W * (H - BAR)); uv = bytes([U0]) * (W * H // 4) + bytes([V0]) * (W * H // 4)
    enc = subprocess.Popen([FF, '-loglevel', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'yuv420p', '-s', f'{W}x{H}', '-r', rate,
                            '-i', 'pipe:0', '-threads', '1', '-c:v', 'mpeg1video', '-q:v', '4', '-g', '30', '-bf', '0',
                            '-flags', '+bitexact', '-fflags', '+bitexact', '-f', 'mpeg1video', dst + '.tmp'], stdin=subprocess.PIPE)
    last = None
    for k in range(n):
        b = (W * (k + 1) + n - 1) // n                 # bar length: whole width on the last picture
        if b != last: row = bytes([YBAR]) * b + bytes([Y0]) * (W - b); bar = row * BAR; last = b
        enc.stdin.write(top + bar + uv)
    enc.stdin.close()
    if enc.wait(): sys.exit(f'make_dummy_movies: ffmpeg failed for {dst}')
    d = open(dst + '.tmp', 'rb').read()
    got = d.count(b'\0\0\1\0')
    if got != n: sys.exit(f'make_dummy_movies: {dst}: {got} pictures encoded, {n} wanted')
    g = d.find(b'\0\0\1\xb8')                      # first GOP header: the marker goes between it and the sequence header
    if not d.startswith(b'\0\0\1\xb3') or g < 0: sys.exit(f'make_dummy_movies: {dst}: no sequence/GOP header')
    open(dst + '.tmp', 'wb').write(d[:g] + MARK + d[g:])
    os.replace(dst + '.tmp', dst)

def main(game, assets, out):
    inv = list(csv.DictReader(open(os.path.join(assets, 'sfd_inventory.csv'))))
    cpath = os.path.join(out, 'dummy_movies.csv')
    cache = {r['path']: r for r in csv.DictReader(open(cpath))} if os.path.exists(cpath) else {}
    rows, keep = [], set()
    for r in sorted(inv, key=lambda r: r['path']):
        rel = r['path']; src = os.path.join(game, rel); st = os.stat(src)
        sub = os.path.basename(os.path.dirname(rel)); name = os.path.splitext(os.path.basename(rel))[0]
        dst = os.path.join(out, 'disc', 'PS2_MOV', sub, name + '.M1V'); keep.add(os.path.abspath(dst))
        c = cache.get(rel)
        if c and c['version'] == VERSION and int(c['sfd_size']) == st.st_size and int(c['sfd_mtime_ns']) == st.st_mtime_ns \
                and os.path.exists(dst) and os.path.getsize(dst) == int(c['bytes']):
            rows.append(c); continue
        nv, rc = sfd_video(src)
        if rc not in RATES: sys.exit(f'make_dummy_movies: {rel}: frame_rate_code {rc} not handled')
        rate, fps = RATES[rc]
        aud = int(r['adx_samples']) / int(r['adx_rate']) if r['adx_rate'] and int(r['adx_rate']) else 0.0
        n = max(nv, math.ceil(aud * fps - 1e-6))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        encode(dst, n, rate)
        rows.append({'path': rel, 'm1v': os.path.relpath(dst, out), 'sfd_size': st.st_size, 'sfd_mtime_ns': st.st_mtime_ns,
                     'rate': rate, 'video_pictures': nv, 'audio_s': '%.3f' % aud, 'pictures': n, 'seconds': '%.3f' % (n / fps),
                     'bytes': os.path.getsize(dst), 'version': VERSION})
        print('%s %d pictures (video %d, audio %.2f s) %.2f s %d B' % (rel, n, nv, aud, n / fps, rows[-1]['bytes']), flush=True)
    for dp, _, fs in os.walk(os.path.join(out, 'disc')):     # files of SFDs no longer in the inventory
        for f in fs:
            p = os.path.abspath(os.path.join(dp, f))
            if p not in keep: os.remove(p); print('removed stale', p)
    with open(cpath + '.tmp', 'w', newline='') as g:
        w = csv.DictWriter(g, ['path', 'm1v', 'sfd_size', 'sfd_mtime_ns', 'rate', 'video_pictures', 'audio_s', 'pictures', 'seconds',
                               'bytes', 'version'])
        w.writeheader(); w.writerows(rows)
    os.replace(cpath + '.tmp', cpath)
    print('dummy movies %d: %.1f s, %d bytes' % (len(rows), sum(float(x['seconds']) for x in rows), sum(int(x['bytes']) for x in rows)))

if __name__ == '__main__':
    if len(sys.argv) != 4: sys.exit(__doc__)
    main(*sys.argv[1:4])
