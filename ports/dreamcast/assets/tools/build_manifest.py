#!/usr/bin/env python3
"""Build ports/dreamcast/assets/manifest.csv from the extraction outputs plus ADX/SFD files.

Usage: build_manifest.py GAME_ROOT ASSETS_DIR
  GAME_ROOT  disc root containing PS2ROOT/ (read only)
  ASSETS_DIR ports/dreamcast/assets (reads extracted/oneps2/*.csv, writes manifest.csv, format_summary.csv)
Format identification is by content signature first, extension second. 'confidence' is
'verified' only where the header was checked against a known spec; otherwise 'tentative'/'unknown'.
"""
import collections, csv, os, struct, sys

# signature -> (format, category, confidence)
SIGS = {
    b'GBIX': ('svr_texture', 'texture', 'tentative'),
    b'NSIF': ('ninja_chunk_NSIF', 'model/motion', 'tentative'),
    b'NGIF': ('ninja_chunk_NGIF', 'model/motion', 'tentative'),
    b'\x57\xe0\xe0\x57': ('havok_packfile', 'collision/physics', 'verified'),
    b'FAPC': ('csd_ui_project', 'ui', 'tentative'),
    b'spac': ('spac', 'unknown', 'unknown'),
    b'one.': ('one_container', 'container', 'verified'),
    b'GIF8': ('gif', 'image', 'verified'),
    b'mmd.': ('mmd', 'unknown', 'unknown'),
    b'ARP.': ('arp', 'unknown', 'unknown'),
    b'CUB.': ('cub', 'unknown', 'unknown'),
    b'GCB.': ('gcb', 'unknown', 'unknown'),
    b'ID. ': ('id', 'unknown', 'unknown'),
    b'\x80\x00': ('cri_adx', 'audio', 'verified'),
    b'\x00\x00\x01\xba': ('mpeg_ps_sofdec', 'movie', 'verified'),
}
EXTCAT = {'svr': 'texture', 'som': 'model', 'sno': 'model', 'snm': 'animation', 'snv': 'animation',
          'sna': 'animation', 'snd': 'model/motion', 'hkx': 'collision/physics', 'fco': 'text',
          'fte': 'font', 'sncp': 'ui', 'set': 'stage_object_placement', 'nut': 'unknown',
          'nep': 'unknown', 'mop': 'unknown', 'dat': 'game_data', 'bin': 'game_data',
          'adx': 'audio', 'aix': 'audio', 'sfd': 'movie', 'gif': 'image'}

def classify(head, ext):
    for k, v in SIGS.items():
        if head.startswith(k): return v
    if head[:4] == b'AIXF': return ('cri_aix', 'audio', 'verified')
    return ('sig_' + head[:4].hex(), EXTCAT.get(ext, 'unknown'), 'unknown')

def adx_meta(b):
    if len(b) < 0x14 or b[:2] != b'\x80\x00': return ''
    off = struct.unpack_from('>H', b, 2)[0]
    enc, bs, bits, ch = b[4], b[5], b[6], b[7]
    rate, samples = struct.unpack_from('>II', b, 8)
    ver = b[0x12]
    loop = ''
    if ver == 4 and off >= 0x2c:
        lf = struct.unpack_from('>I', b, 0x24)[0]
        if lf: loop = ' loop=%d-%d' % struct.unpack_from('>II', b, 0x28 + 4)  # start/end sample
    elif ver == 3 and off >= 0x20:
        lf = struct.unpack_from('>I', b, 0x18)[0]
        if lf: loop = ' loop=%d-%d' % (struct.unpack_from('>I', b, 0x1c)[0], struct.unpack_from('>I', b, 0x24)[0])
    return f'enc={enc} ch={ch} rate={rate} samples={samples} dur={samples/rate:.2f}s ver={ver}{loop}'

def main(game, assets):
    ex = os.path.join(assets, 'extracted', 'oneps2')
    rows = []
    pm, lr = {}, collections.defaultdict(list)
    if os.path.exists(os.path.join(assets, 'afs_pathmap.csv')):
        pm = {r['afs_index']: r['logical_path'] for r in csv.DictReader(open(os.path.join(assets, 'afs_pathmap.csv')))}
    if os.path.exists(os.path.join(assets, 'afs_langremap.csv')):
        for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))):
            lr[r['to_index']].append(f"lang{r['lang_code']}_of={r['from_index']}")
    fmt = collections.Counter(); fbytes = collections.Counter()
    for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))):
        rows.append(['afs', r['afs_index'], r['raw_file'], 'extracted/oneps2/raw/' + r['raw_file'], r['size'],
                     r['signature'], 'one_container', 'container', 'verified',
                     ' '.join([f"one_entries={r['one_entries']}"] + ([f"logical_path={pm[r['afs_index']]}"] if r['afs_index'] in pm else []) + lr.get(r['afs_index'], [])),
                     'extracted', 'not_converted', '', ''])
    for r in csv.DictReader(open(os.path.join(ex, 'one_tree.csv'))):
        if r['is_container'] == '1': continue
        parts = r['path'].split('/')
        rel = os.path.join('extracted/oneps2/unpacked', parts[0], *[p.replace('/', '_') + '.d' for p in parts[1:-1]], parts[-1])
        p = os.path.join(assets, rel)
        head = open(p, 'rb').read(16) if os.path.exists(p) else b''
        ext = parts[-1].rsplit('.', 1)[-1].lower() if '.' in parts[-1] else ''
        f, c, conf = classify(head, ext)
        issue = '' if os.path.exists(p) else 'missing_on_disk'
        if conf != 'verified': issue = (issue + ' format_unverified').strip()
        rows.append(['afs_one', r['afs_index'], r['path'], rel, r['size'], head[:4].hex(), f, c, conf, '',
                     'extracted' if not issue.startswith('missing') else 'missing', 'not_converted', '', issue])
        fmt[(ext, f, c, conf)] += 1; fbytes[(ext, f, c, conf)] += int(r['size'])
    pr = os.path.join(game, 'PS2ROOT')
    for sub in ('ADX', 'PS2_MOV'):
        for dp, dn, fn in sorted(os.walk(os.path.join(pr, sub))):
            dn.sort()
            for n in sorted(fn):
                p = os.path.join(dp, n); rel = os.path.relpath(p, game)
                head = open(p, 'rb').read(0x40)
                ext = n.rsplit('.', 1)[-1].lower()
                f, c, conf = classify(head, ext)
                if 'VOICE' in rel: c = 'voice'
                elif 'JINGLE' in rel: c = 'music/jingle'
                elif sub == 'ADX' and c == 'audio': c = 'music/sfx'
                meta = adx_meta(head) if f == 'cri_adx' else ''
                rows.append(['disc', '', rel, 'original:' + rel, os.path.getsize(p), head[:4].hex(), f, c, conf, meta,
                             'in_place', 'not_converted', '', '' if conf == 'verified' else 'format_unverified'])
                fmt[(ext, f, c, conf)] += 1; fbytes[(ext, f, c, conf)] += os.path.getsize(p)
    with open(os.path.join(assets, 'manifest.csv'), 'w', newline='') as g:
        w = csv.writer(g)
        w.writerow(['source', 'afs_index', 'original_path', 'extracted_path', 'size', 'signature_hex', 'format',
                    'category', 'confidence', 'metadata', 'extraction_status', 'conversion_status', 'dc_destination', 'issues'])
        w.writerows(rows)
    with open(os.path.join(assets, 'format_summary.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['ext', 'format', 'category', 'confidence', 'count', 'bytes'])
        for k, v in sorted(fmt.items(), key=lambda kv: -fbytes[kv[0]]): w.writerow([*k, v, fbytes[k]])
    print(f'manifest rows {len(rows)}')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
