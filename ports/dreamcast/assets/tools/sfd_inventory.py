#!/usr/bin/env python3
"""Inspect Sofdec SFD files (MPEG program stream): stream ids, byte totals, MPEG video sequence header
(resolution, frame rate, bitrate, MPEG-1/2), and the ADX header of the first audio packet.
Usage: sfd_inventory.py GAME_ROOT OUT.csv
"""
import collections, csv, os, struct, sys

FR = {1: 23.976, 2: 24, 3: 25, 4: 29.97, 5: 30, 6: 50, 7: 59.94, 8: 60}

def scan(p):
    d = open(p, 'rb').read()
    i, n = 0, len(d); streams = collections.Counter(); seq = None; mpeg2 = None; adx = None; packs = 0
    while i + 4 <= n:
        if d[i:i + 3] != b'\0\0\1':
            j = d.find(b'\0\0\1', i + 1)
            if j < 0: break
            i = j; continue
        sid = d[i + 3]
        if sid == 0xBA:
            packs += 1
            if mpeg2 is None: mpeg2 = (d[i + 4] >> 6) == 1
            i += 14 + (d[i + 13] & 7) if (d[i + 4] >> 6) == 1 else 12
            continue
        if sid == 0xB9: break
        if sid < 0xBB: i += 4; continue
        ln = struct.unpack_from('>H', d, i + 4)[0]
        body = d[i + 6:i + 6 + ln]
        streams[hex(sid)] += ln
        if 0xE0 <= sid <= 0xEF and seq is None:
            k = body.find(b'\0\0\1\xb3')
            if k >= 0:
                h = body[k + 4:k + 12]
                w = (h[0] << 4) | (h[1] >> 4); ht = ((h[1] & 15) << 8) | h[2]
                fr = FR.get(h[3] & 15); br = ((h[4] << 10) | (h[5] << 2) | (h[6] >> 6)) * 400
                ext = body.find(b'\0\0\1\xb5', k)
                seq = (w, ht, fr, br, 'MPEG-2' if ext >= 0 else 'MPEG-1')
        if 0xC0 <= sid <= 0xDF and adx is None:
            k = body.find(b'\x80\x00')
            if k >= 0 and k + 16 <= len(body) and body[k + 4] == 3:
                b = body[k:]
                adx = (b[7], struct.unpack_from('>I', b, 8)[0], struct.unpack_from('>I', b, 12)[0])
        i += 6 + ln
    return streams, seq, adx, packs, mpeg2

def main(game, out):
    root = os.path.join(game, 'PS2ROOT', 'PS2_MOV'); rows = []
    for dp, dn, fn in sorted(os.walk(root)):
        dn.sort()
        for f in sorted(fn):
            p = os.path.join(dp, f); st, seq, adx, packs, m2 = scan(p)
            w, h, fr, br, kind = seq or ('', '', '', '', '')
            ch, rate, samples = adx or ('', '', '')
            dur = round(samples / rate, 2) if adx else ''
            rows.append([os.path.relpath(p, game), os.path.getsize(p), 'mpeg2-ps' if m2 else 'mpeg1-ps', packs,
                         ' '.join(f'{k}:{v}' for k, v in sorted(st.items())), kind, w, h, fr, br, ch, rate, samples, dur])
    with open(out, 'w', newline='') as g:
        wr = csv.writer(g)
        wr.writerow(['path', 'size', 'container', 'packs', 'stream_bytes', 'video', 'width', 'height', 'fps',
                     'video_bitrate', 'adx_channels', 'adx_rate', 'adx_samples', 'seconds'])
        wr.writerows(rows)
    print(f'{len(rows)} movies')

if __name__ == '__main__':
    main(*sys.argv[1:3])
