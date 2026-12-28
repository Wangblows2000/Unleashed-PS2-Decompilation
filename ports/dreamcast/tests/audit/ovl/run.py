#!/usr/bin/env python3
"""Code-overlay link test (docs/ABI_AUDIT.md section 20, tools/audit/patches/ovl_*.patch).
usage, from ports/dreamcast after `. ./env.sh`:  ~/src/venv/bin/python tests/audit/ovl/run.py
  env OVL_OUT     overlays.py output dir (manifest.json, fn_<N>.txt, img/<N>.SH4); default build/overlays, else build-abi/ovl/out
      OVL_ELF     main ELF linked with the overlay patches (default: build/ + the lead's ELF when it holds dc_ovl_tramp)
      OVL_REPORT  gamelink report.txt of that link (ovlthunk lines)
      OVL_REF     reference ELF without the patches (RAM comparison; default build-snap/unleashed_b19.elf)
  1 the patches apply to (or are integrated in) their tree files
  2 loader evidence: func_0053B870's calls and its two callers in func_000E8C10 (SLUS disassembly); FILEIO version
    handshake (sceOpen 0x65D770 fails before the RPC unless init's reply word 0 is the EE library's "3100") and the fix
  3 every main-code reference into an overlay region resolves: each jal / j target in main code and each main-data word
    holding an overlay function start names a function of an overlay of that region (host dc_overlay_resolve over the
    images' descriptor tables); each main-data word is in that overlay's main patch table
  4 images: DCO4 header (magic, id, load, window, page sums, extents = manifest), function table sorted and pointing at
    each func_X of the image's own link (at its window), own / main code-pointer words in range, no trap stubs
  5 main ELF: each report ovlthunk name is a 16-byte thunk (PS2 address literal, jump to dc_ovl_tramp); game_funcs holds
    no overlay address; other overlay-region func_X names are 12-byte family forwarders only; RAM against OVL_REF
    (overlay-region functions freed, thunks + newly linked overlay callees added, section sizes)
Output: build-abi/ovl/test/. Exit status 0 = all checks pass (sections without inputs print an info line)."""
import os, sys, re, json, struct, subprocess, tempfile, shutil, bisect, collections
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
O = os.path.join('build-abi', 'ovl', 'test'); os.makedirs(O, exist_ok=True)
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:400]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
LO, HI, BOSS = 0x008CEA00, 0x009A6980, 0x00983B00
ELFB = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
w = lambda a: struct.unpack_from('<I', ELFB, 0x200 + a - 0xD0000)[0]

# 1 patches
for p, files in (('ovl_gamelink.patch', 'tools/gamelink.py'), ('ovl_makefile.patch', 'Makefile'), ('ovl_overlays.patch', 'tools/overlays.py'),
                 ('ovl_platform.patch', 'src/platform/dc_mips_rt.c src/platform/dc_overlay.c src/platform/dc_overlay.h'),
                 ('ovl_game.patch', 'src/game/sdk_map.txt src/game/overlay_roots.txt'), ('ovl_test_rules.patch', 'tests/translator/test_rules.py'),
                 ('fio_version.patch', 'src/platform/dc_rpc_iop.c')):
    pp = os.path.join('tools', 'audit', 'patches', p)
    if not os.path.exists(pp): check(f'{p} present', False); continue
    if PS.integrated(pp)[0]: check(f'{p} integrated ({files})', True); continue
    sup = {'ovl_overlays.patch': ('tools/overlays.py', 'DCO4 = 0x344F4344'),
           'ovl_platform.patch': ('src/platform/dc_overlay.h', 'DC_OVL_MAGIC 0x324F4344u')}.get(p)
    if sup and sup[1] in open(sup[0]).read():   # its relocated whole-image (DCO1) loader was replaced by demand-paged DCO4 images
        check(f'{p} superseded by the demand-paged DCO4 images ({sup[0]})', True); continue
    td = tempfile.mkdtemp(prefix='ovlp'); base = os.path.join(td, 'ports', 'dreamcast')
    for f in files.split():
        if os.path.exists(f): os.makedirs(os.path.dirname(os.path.join(base, f)), exist_ok=True); shutil.copy(f, os.path.join(base, f))
    r = subprocess.run(['patch', '-p1', '-s', '--dry-run', '-d', td, '-i', os.path.abspath(pp)], capture_output=True, text=True)
    check(f'{p} applies to the current {files}', r.returncode == 0, r.stdout + r.stderr)
    shutil.rmtree(td, ignore_errors=True)

# 2 loader evidence
body = [w(0x53B870 + 4 * k) for k in range(36)]
calls = [(x & 0x3FFFFFF) << 2 for x in body if x >> 26 == 3]
check('func_0053B870 = read 0x53B900, FlushCache 0x6584E0 x2, memset 0x67ECC8, static-init table 0x539FB0; '
      'called from func_000E8C10 at 0xE8C5C (ENM) and 0xE8D14 (boss)',
      calls == [0x53B900, 0x6584E0, 0x6584E0, 0x67ECC8, 0x539FB0] and all(w(a) == (3 << 26) | (0x53B870 >> 2) for a in (0xE8C5C, 0xE8D14)),
      [hex(c) for c in calls])

# 2b FILEIO version handshake: the overlay read goes through sceOpen 0x65D770, which fails before its RPC unless the
# IOP version stored by FILEIO init matches the EE library's (fio_version.patch)
def lui_addr(lo, hi):
    """{addr: [insn addr]} for lui rX + addiu / lw / sw (rX) pairs in [lo, hi)"""
    lu, out = {}, collections.defaultdict(list)
    for a in range(lo, hi, 4):
        x = w(a); op, rs, rt, im = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
        if op == 0x0F: lu[rt] = im << 16; continue
        if op in (0x09, 0x23, 0x2B) and rs in lu: out[(lu[rs] + (im - 0x10000 if im & 0x8000 else im)) & 0xFFFFFFFF].append(a)
    return out
jal = lambda t: (3 << 26) | (t >> 2)
chk = lui_addr(0x65D478, 0x65D504); ini = lui_addr(0x65D3A0, 0x65D458)
ee_ver = ELFB[0x200 + 0x77BF5C - 0xD0000:][:4]
fio_ev = (w(0x65D7E4) == jal(0x65D478) and w(0x65D7FC) == 0x3C02FFFE and w(0x65D804) == 0x3442FFFC   # sceOpen: check != 0 -> -0x20004
          and [w(a) for a in (0x65D4AC, 0x65D4C4, 0x65D4D8)] == [jal(0x67EA78)] * 3                  # memcmp x3, n = 4
          and {0x8A8E28, 0x77BF5C, 0x77C020} <= set(chk) and 0x8A8E28 in ini and 0x8A8340 in ini        # init: reply word 0 -> 0x8A8E28
          and w(0x65D3E4) == jal(0x65CBD8) and w(0x65D3C4) == 0x240500FF and ee_ver == b'3100')
check('FILEIO: sceOpen (0x65D770) returns -0x20004 before its RPC unless the IOP version FILEIO init (fno 255, 0x65D270) '
      'stored at 0x8A8E28 memcmp()s equal to the EE library\'s "3100" (0x77BF5C) or *(0x77C020) (0x65D478)', fio_ev, ee_ver)
def patched(patch, rel):
    """rel's text with patch applied (the tree file when the patch is integrated)"""
    pp = os.path.join('tools', 'audit', 'patches', patch)
    if not os.path.exists(pp) or PS.integrated(pp)[0]: return open(rel).read()
    td = tempfile.mkdtemp(prefix='ovlq'); base = os.path.join(td, 'ports', 'dreamcast', rel)
    os.makedirs(os.path.dirname(base)); shutil.copy(rel, base)
    subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(pp)], capture_output=True)
    t = open(base).read(); shutil.rmtree(td, ignore_errors=True); return t
c255 = re.search(r'case 255:(.*?)return;', patched('fio_version.patch', 'src/platform/dc_rpc_iop.c'), re.S)
check('FILEIO init reply word 0 = "3100" (src/platform/dc_rpc_iop.c, with fio_version.patch)',
      bool(c255) and re.search(r'memcpy\(recv, "3100", 4\)', c255.group(1)) is not None, c255.group(1)[:300] if c255 else 'no case 255')

# overlay inputs
OUT = os.environ.get('OVL_OUT') or next((d for d in ('build/overlays', 'build-abi/ovl/out') if os.path.exists(os.path.join(d, 'manifest.json'))), None)
if not OUT:
    print('info: no overlays.py output (build/overlays or build-abi/ovl/out), sections 3-5 skipped')
    print(f'ovl test: {len(FAILS)} failures'); sys.exit(1 if FAILS else 0)
man = json.load(open(os.path.join(OUT, 'manifest.json')))['overlays']
fns = {n: [int(l, 16) for l in open(os.path.join(OUT, f'fn_{n}.txt')) if l.strip()] for n in man}
print(f'info: overlays from {OUT}: {len(man)} overlays, {sum(map(len, fns.values()))} functions')
# a main-code target is an entry only in the overlay where it follows a function end: 0x91A810 / 0x923280 are ENM_NIGH
# functions and lie inside ENM_DAY functions (a nested copy there branched back before its start: mips2c failure, b19)
if 'ENM_DAY' in man and 'ENM_NIGH' in man:
    md, mn = set(man['ENM_DAY'].get('main_mid', [])), set(man['ENM_NIGH'].get('main_mid', []))
    check('main-code targets: 0x91A810 / 0x923280 mid-function in ENM_DAY (no entry there), functions of ENM_NIGH; '
          'ENM_NIGH has no mid-function main target',
          {0x91A810, 0x923280} <= md and not mn and {0x91A810, 0x923280} <= set(fns['ENM_NIGH']) and not {0x91A810, 0x923280} & set(fns['ENM_DAY']),
          (sorted(map(hex, md)), sorted(map(hex, mn))))
fj = os.path.join(OUT, 'fails.json')
if os.path.exists(fj):
    fl = json.load(open(fj))
    check(f'every overlay chunk translates and compiles ({sum(len(m["chunks"]) for m in man.values())} chunks)', not fl, fl)

def unpack_pages(d, off, code, info):
    """the plain image of a DCO4 file, by a decoder of its own (LZ4 block format) -> (bytes, the file offset behind the last page)"""
    out = bytearray()
    for k, i in enumerate(info):
        n = i & 0x7FFFFFFF; r = (n + 2047) // 2048 * 2048; want = min(0x10000, code - 0x10000 * k); off += r
        if i >> 31: out += d[off - r:off - r + n]; continue
        z = d[off - n:off]                                # a packed page ends with its last sector, the padding is before it
        o = bytearray(); p = 0
        while p < len(z):
            t = z[p]; p += 1; l = t >> 4
            if l == 15:
                while True:
                    l += z[p]; p += 1
                    if z[p - 1] != 255: break
            o += z[p:p + l]; p += l
            if p >= len(z): break
            q = len(o) - (z[p] | z[p + 1] << 8); p += 2; l = (t & 15) + 4
            if l == 19:
                while True:
                    l += z[p]; p += 1
                    if z[p - 1] != 255: break
            for j in range(l): o.append(o[q + j])
        if len(o) != want: return b'', 0
        out += o
    return bytes(out), off
def page_sum(b):
    s = 0
    for w in struct.unpack(f'<{len(b) // 4}I', b): s = ((s << 5 & 0xFFFFFFFF | s >> 27) ^ w) * 0x9E3779B1 & 0xFFFFFFFF
    return s

# 4 images (parsed first: section 3 resolves through their descriptors)
desc = {}
for n in sorted(man):
    pth = os.path.join(OUT, 'img', n + '.SH4')
    if not os.path.exists(pth): print(f'info: {pth} missing (overlays.py image not run), image checks skipped for {n}'); continue
    d = open(pth, 'rb').read(); m = man[n]
    (magic, oid, load, va, code, npg, cstart, cend, fend, nfn, fn_off, nown, own_off, nmain, main_off, unres, msig,
     mnfn, hot, code_off) = struct.unpack_from('<20I', d); sums = struct.unpack_from('<32I', d, 96)
    info = struct.unpack_from('<32I', d, 224)[:npg]; b, zend = unpack_pages(d, code_off, code, info)
    hdr_ok = (magic == 0x344F4344 and oid == m['id'] and load == m['load'] and 0x60000000 <= va and va + 0x10000 * npg <= 0x61000000
              and npg == (code + 0xFFFF) // 0x10000 <= 32 and hot <= code and fn_off == 2048 and code_off == (main_off + 12 * nmain + 2047) // 2048 * 2048
              and own_off == fn_off + 8 * nfn and main_off == own_off + 8 * nown and len(d) == zend and len(b) == code
              and all(page_sum(b[0x10000 * k:0x10000 * (k + 1)]) == sums[k]
                      for k in range(npg)) and (cstart, cend, fend) == (load + 0x40, load + 0x40 + m['text'], load + 0x40 + m['text'] + m['data']))
    tab = [struct.unpack_from('<2I', d, fn_off + 8 * k) for k in range(nfn)]
    own = [struct.unpack_from('<2I', d, own_off + 8 * k) for k in range(nown)]
    mainp = [struct.unpack_from('<3I', d, main_off + 12 * k) for k in range(nmain)]
    sym = {}
    e0 = os.path.join(OUT, 'img', f'{n}.elf')   # linked at its window: symbol values are the run-time addresses
    if os.path.exists(e0):
        for l in subprocess.run(['sh-elf-nm', e0], capture_output=True, text=True).stdout.splitlines():
            f = l.split()
            if len(f) == 3 and re.fullmatch(r'_func_[0-9A-F]{8}', f[2]): sym[int(f[2][6:], 16)] = int(f[0], 16)
    sh = {p for _, p in tab}
    tab_ok = [a for a, _ in tab] == fns[n] and all(sym.get(a) == p and va <= p < va + code for a, p in tab) and nfn == m['functions']
    patch_ok = (all(cend <= at < fend and (v in sh or not va <= v < va + code) for at, v in own) and sum(v == 0 for _, v in own) == unres
                and all(0x00600000 <= at < LO and t in fns[n] and sym.get(t) == v for at, v, t in mainp))
    rep = json.load(open(os.path.join(OUT, 'img', 'images.json'))).get(n, {}) if os.path.exists(os.path.join(OUT, 'img', 'images.json')) else {}
    check(f'image {n}: DCO4 header / page sums, window 0x{va:08X} ({npg} pages), {nfn} functions -> own func_X, '
          f'{nown} own + {nmain} main code-pointer words in range, 0 trap stubs',
          hdr_ok and tab_ok and patch_ok and rep.get('traps') == [], dict(hdr=hdr_ok, tab=tab_ok, patch=patch_ok, traps=rep.get('traps')))
    if os.path.exists(e0):   # no function spans two 64 KiB pages (demand-paged frames; tools/overlays.py crossing)
        span = []
        for l in subprocess.run(['sh-elf-nm', '-S', e0], capture_output=True, text=True).stdout.splitlines():
            f = l.split()
            if len(f) == 4 and f[2] in 'Tt' and int(f[1], 16) and int(f[0], 16) >> 16 != (int(f[0], 16) + int(f[1], 16) - 1) >> 16:
                span.append(f[3])
        check(f'image {n}: no function spans two 64 KiB pages', not span, span[:6])
    desc[n] = dict(load=load, cstart=cstart, fend=fend, fn=[a for a, _ in tab], main={(at, t) for at, _, t in mainp})

# 3 main-code references
def resolve(a):
    """host dc_overlay_resolve: overlays of a's region whose descriptor range and function table hold a"""
    return [n for n, d in desc.items() if (d['load'] >= BOSS) == (a >= BOSS) and d['cstart'] <= a < d['fend']
            and bisect.bisect_left(d['fn'], a) < len(d['fn']) and d['fn'][bisect.bisect_left(d['fn'], a)] == a]
calls = collections.defaultdict(list)
for a in range(0xD0000, 0x6FF200, 4):
    x = w(a)
    if x >> 26 in (2, 3) and LO <= (x & 0x3FFFFFF) << 2 < HI: calls[(x & 0x3FFFFFF) << 2].append(a)
if desc:
    unres = {hex(t): [hex(c) for c in cs] for t, cs in calls.items() if not resolve(t)}
    check(f'main code: {len(calls)} jal / j targets in the overlay regions, each a function of a resident-able overlay',
          not unres, unres)
    starts = collections.defaultdict(set)
    for n, d in desc.items():
        for a in d['fn']: starts[a].add(n)
    ps = open(os.path.join('build', 'psdata.bin'), 'rb').read() if os.path.exists(os.path.join('build', 'psdata.bin')) else None
    if ps:
        words = [(0x00600000 + 4 * k, v) for k, v in enumerate(struct.unpack_from(f'<{(LO - 0x00600000) // 4}I', ps)) if v in starts]
        miss = [(hex(at), hex(v)) for at, v in words if not all((at, v) in desc[n]['main'] for n in starts[v])]
        check(f'main data: {len(words)} words holding overlay function starts, each in the defining overlays\' main patch tables',
              not miss, miss[:10])
    else: print('info: build/psdata.bin missing, main-data check skipped')
open(os.path.join(O, 'main_refs.txt'), 'w').write(''.join(f'{t:08X} {",".join(resolve(t)) or "UNRESOLVED"} callers {" ".join(f"{c:08X}" for c in cs)}\n'
                                                           for t, cs in sorted(calls.items())))

# 5 main ELF + report
def pick(env, *cands):
    v = os.environ.get(env)
    return v if v else next((c for c in cands if os.path.exists(c)), None)
elf = pick('OVL_ELF', 'build-abi/ovl/link/main.elf'); rpt = pick('OVL_REPORT', 'build-abi/ovl/link/report.txt')
ref = pick('OVL_REF', 'build-snap/unleashed_b19.elf', 'build-abi/pmf/b18.elf')
def nm(p):
    r = subprocess.run(['sh-elf-nm', '-S', p], capture_output=True, text=True).stdout
    return [l.split() for l in r.splitlines()]
def game_funcs(p, sy):
    """PS2 -> SH-4 address of every linked game function (gamelink fnptr.c table game_funcs in the ELF)"""
    if '_game_funcs' not in sy: return {}
    secs = [(int(m.group(1), 16), int(m.group(2), 16), int(m.group(3), 16)) for m in
            re.finditer(r'PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', subprocess.run(['sh-elf-readelf', '-S', '-W', p], capture_output=True, text=True).stdout)]
    raw = open(p, 'rb').read()
    def rd(a, n): return next(raw[o + a - va:o + a - va + n] for va, o, z in secs if va <= a and a + n <= va + z)
    c = struct.unpack('<I', rd(sy['_game_funcs_count'][0], 4))[0]
    t = struct.unpack_from(f'<{2 * c}I', rd(sy['_game_funcs'][0], 8 * c))
    return dict(zip(t[0::2], t[1::2]))
def syms(p):
    rows = nm(p)   # asm-defined symbols (the thunks) carry no .size: (address, None)
    return {f[-1]: (int(f[0], 16), int(f[1], 16) if len(f) == 4 else None) for f in rows if len(f) in (3, 4)}, rows
if elf and rpt:
    th = dict((s, int(a, 16)) for s, a in re.findall(r'^ovlthunk (\S+) ([0-9A-F]{8})$', open(rpt).read(), re.M))
    sy, rows = syms(elf)
    gf = game_funcs(elf, sy)
    # thunks: exactly the report's ovlthunk names, 16 bytes each, literal = PS2 address, jump to dc_ovl_tramp
    bad = {}
    for s, a in th.items():
        v = sy.get('_' + s)
        if not v or v[1] not in (None, 16): bad[s] = v and v[1]; continue
        d = subprocess.run(['sh-elf-objdump', '-s', f'--start-address=0x{v[0]:x}', f'--stop-address=0x{v[0] + 16:x}', elf], capture_output=True, text=True).stdout
        hx = ''.join(''.join(l.split()[1:5]) for l in d.splitlines() if re.match(r'^ [0-9a-f]{8} ', l))
        b = bytes.fromhex(hx[:32]) if len(hx) >= 32 else b''
        if len(b) < 16 or struct.unpack_from('<4H', b) != (0xD101, 0xD002, 0x402B, 0x0009) or struct.unpack_from('<I', b, 8)[0] != a \
                or struct.unpack_from('<I', b, 12)[0] != sy.get('_dc_ovl_tramp', (0,))[0]: bad[s] = hx[:32]
    unres = {s: hex(a) for s, a in th.items() if desc and not resolve(a)}
    ovl_in_gf = sorted(hex(a) for a in gf if LO <= a < HI)
    # other overlay-region func_X names: only 12-byte family forwarders (a family file defining main and overlay
    # instances: mov.l lit, r1; jmp @r1 to the family's shared main body), never in game_funcs / fnptr
    fwd = {f: v for f, v in sy.items() if re.fullmatch(r'_func_[0-9A-F]{8}', f) and LO <= int(f[6:], 16) < HI and f[1:] not in th}
    fwd_bad = {}
    for f, (va, sz) in fwd.items():
        d = subprocess.run(['sh-elf-objdump', '-d', f'--start-address=0x{va:x}', f'--stop-address=0x{va + sz:x}', elf], capture_output=True, text=True).stdout
        if sz != 12 or 'jmp\t@r1' not in d: fwd_bad[f] = (sz, d[-200:])
    check(f'main ELF: {len(th)} overlay functions named by main code, each a 16-byte thunk (PS2 address, dc_ovl_tramp) resolving '
          f'in an overlay image; no overlay address in game_funcs; other overlay-region func_X names only family forwarders '
          f'({len(fwd)}); dc_ovl_tramp / dc_overlay_load linked',
          not bad and not unres and not ovl_in_gf and not fwd_bad and '_dc_ovl_tramp' in sy and '_dc_overlay_load' in sy,
          dict(bad=dict(list(bad.items())[:8]), unres=unres, gf=ovl_in_gf[:8], fwd=dict(list(fwd_bad.items())[:3])))
    print('info: thunks: ' + ', '.join(f'{s} -> {",".join(resolve(a)) or "?"}' for s, a in sorted(th.items())))
    if ref:
        rsy, _ = syms(ref); rgf = game_funcs(ref, rsy)
        def by_addr(S):   # address -> size (aliases at one address: the sized symbol)
            d = {}
            for va, z in S.values(): d[va] = max(d.get(va, 0), z or 0)
            return d
        ra, ma = by_addr(rsy), by_addr(sy)
        freed = {a: ra.get(v, 0) for a, v in rgf.items() if LO <= a < HI}
        roots = os.path.join('build-abi', 'ovl', 'src', 'game', 'overlay_roots.txt')
        rr = {int(l.split()[0][5:], 16) for l in open(roots) if l.startswith('func_')} if os.path.exists(roots) else set()
        new = {a: ma.get(v, 0) for a, v in gf.items() if a in rr and a not in rgf}
        rt = sum(sy[k][1] or 0 for k in sy if k in ('_dc_ovl_tramp',) or k.startswith('_dc_overlay') or k.startswith('_dc_ovl'))
        sz = lambda p: {l.split()[0]: int(l.split()[1]) for l in subprocess.run(['sh-elf-size', '-A', p], capture_output=True, text=True).stdout.splitlines()
                        if l.split() and l.split()[0].startswith('.') and len(l.split()) >= 2 and l.split()[1].isdigit()}
        s0, s1 = sz(ref), sz(elf)
        print(f'info: RAM vs {ref}: freed {len(freed)} overlay-region functions linked as main code ({sum(freed.values())} B SH-4); '
              f'added {len(th)} thunks ({16 * len(th)} B), {len(new)} main functions the overlay images call that the reference '
              f'did not link ({sum(new.values())} B), overlay runtime {rt} B; sections ' +
              ', '.join(f'{k} {s0.get(k, 0)} -> {s1.get(k, 0)} ({s1.get(k, 0) - s0.get(k, 0):+d})' for k in ('.text', '.cold', '.data', '.rodata', '.bss')))
else: print('info: no overlay-patched main ELF + report (OVL_ELF / OVL_REPORT, build-abi/ovl/link/), section 5 skipped')

print(f'ovl test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
