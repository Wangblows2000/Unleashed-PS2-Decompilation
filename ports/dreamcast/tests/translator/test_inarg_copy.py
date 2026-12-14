"""i27: tools/mips2c.py inarg_words (incoming stack-argument copy: the words read) on hand-written MIPS bodies, one
per rule. python3 tests/translator/test_inarg_copy.py [path/to/mips2c.py]  (exit 0 = all pass)"""
import importlib.util, os, sys
here = os.path.dirname(os.path.abspath(__file__))
path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(here, '..', '..', 'tools', 'mips2c.py')
spec = importlib.util.spec_from_file_location('mips2c', path); M = importlib.util.module_from_spec(spec); spec.loader.exec_module(M)
def I(mn, *ops): return ('ins', mn, [str(o) for o in ops])
def L(name): return ('label', name)
PRO = [I('addiu', 'sp', 'sp', '-32')]
EPI = [I('jr', 'ra'), I('addiu', 'sp', 'sp', '32')]
R = M.INARG_RMAX
cases = [
    # name, body, inarg, pubs (body index, target), function name, expected
    ('loads at known offsets', PRO + [I('lw', 'a0', '32(sp)'), I('lw', 'a1', '40(sp)')] + EPI, 64, [], 'f', [0, 8]),
    ('$-prefixed register', PRO + [I('lw', '$a0', '44(sp)')] + EPI, 64, [], 'f', [12]),
    ('sub-word load: its word', PRO + [I('lbu', 'a0', '37(sp)'), I('lh', 'a1', '42(sp)')] + EPI, 64, [], 'f', [4, 8]),
    ('ld: two words', PRO + [I('ld', 'a0', '44(sp)')] + EPI, 64, [], 'f', [12, 16]),
    ('lq ignores the low 4 bits', PRO + [I('lq', 'a0', '40(sp)')] + EPI, 64, [], 'f', [0, 4, 8, 12]),
    ('lwl: the aligned word', PRO + [I('lwl', 'a0', '35(sp)')] + EPI, 64, [], 'f', [0]),
    ('ldr: the aligned doubleword', PRO + [I('ldr', 'a0', '37(sp)')] + EPI, 64, [], 'f', [0, 4]),
    ('own-frame accesses do not count', PRO + [I('sw', 'ra', '28(sp)'), I('lw', 'ra', '28(sp)'), I('lw', 'a0', '32(sp)')] + EPI, 64, [], 'f', [0]),
    ('stores only: nothing to copy', PRO + [I('sw', 'a0', '36(sp)'), I('sd', 'a1', '40(sp)')] + EPI, 64, [], 'f', []),
    ('store then load: still copied', PRO + [I('sw', 'a0', '36(sp)'), I('lw', 'a1', '36(sp)')] + EPI, 64, [], 'f', [4]),
    ('past inarg: not copied', PRO + [I('lw', 'a0', '32(sp)'), I('lw', 'a1', '100(sp)')] + EPI, 64, [], 'f', [0]),
    ('sp copied to a register', PRO + [I('move', 'fp', 'sp'), I('lw', 'a0', '32(sp)')] + EPI, 64, [], 'f', None),
    ('sp-derived pointer', PRO + [I('addiu', 'a0', 'sp', '32'), I('lw', 'a1', '32(sp)')] + EPI, 64, [], 'f', None),
    ('sp stored', PRO + [I('sw', 'sp', '0(a0)')] + EPI, 64, [], 'f', None),
    ('sp loaded', PRO + [I('lw', 'sp', '0(a0)')] + EPI, 64, [], 'f', None),
    ('sp as an index', PRO + [I('addu', 'a0', 'a1', 'sp'), I('lw', 'a1', '32(sp)')] + EPI, 64, [], 'f', None),
    ('sp offset unknown at a merge', [I('beqz', 'a0', 'L1'), I('addiu', 'sp', 'sp', '-32'), I('addiu', 'sp', 'sp', '-16'),
                                      L('L1'), I('lw', 'a0', '40(sp)')] + EPI, 64, [], 'f', None),
    ('publishing call far below: ok', [I('addiu', 'sp', 'sp', -R - 16), I('lw', 'a0', f'{R + 16}(sp)'), I('jal', 'g'), I('nop'),
                                       I('jr', 'ra'), I('addiu', 'sp', 'sp', R + 16)], 64, [(2, 'g')], 'f', [0]),
    ('publishing call within RMAX', PRO + [I('lw', 'a0', '32(sp)'), I('jal', 'g'), I('nop')] + EPI, 64, [(2, 'g')], 'f', None),
    ('indirect publishing call within RMAX', PRO + [I('lw', 'a0', '32(sp)'), I('jalr', 't9'), I('nop')] + EPI, 64, [(2, None)], 'f', None),
    ('self call: reach = inarg', [I('addiu', 'sp', 'sp', '-208'), I('lw', 'v1', '216(sp)'), I('jal', 'f'), I('nop'),
                                  I('jr', 'ra'), I('addiu', 'sp', 'sp', '208')], 64, [(2, 'f')], 'f', [8]),
    ('other callee: RMAX, not this inarg', [I('addiu', 'sp', 'sp', '-128'), I('lw', 'v1', '136(sp)'), I('jal', 'g'), I('nop'),
                                           I('jr', 'ra'), I('addiu', 'sp', 'sp', '128')], 64, [(2, 'g')], 'f', None),
    ('self call: frame smaller than inarg', [I('addiu', 'sp', 'sp', '-48'), I('lw', 'v1', '56(sp)'), I('jal', 'f'), I('nop'),
                                             I('jr', 'ra'), I('addiu', 'sp', 'sp', '48')], 64, [(2, 'f')], 'f', None),
    ('delay slot frees the frame before the call', [I('addiu', 'sp', 'sp', -R - 16), I('lw', 'a0', f'{R + 16}(sp)'),
                                                    I('j', 'g'), I('addiu', 'sp', 'sp', R + 16)], 64, [(2, 'g')], 'f', None),
    ('tail call at the entry sp', PRO + [I('lw', 'a0', '32(sp)'), I('addiu', 'sp', 'sp', '32'), I('j', 'g'), I('nop')], 64, [(3, 'g')], 'f', None),
    ('a publishing site with no index', PRO + [I('lw', 'a0', '32(sp)')] + EPI, 64, [(None, None)], 'f', None),
    ('non-publishing calls do not count', PRO + [I('lw', 'a0', '32(sp)'), I('jal', 'g'), I('nop')] + EPI, 64, [], 'f', [0]),
]
fails = 0
for nm, body, inarg, pubs, fn, want in cases:
    got = M.inarg_words(body, None, inarg, pubs, fn)
    ok = got == want
    fails += not ok
    if not ok: print(f'FAIL {nm}: got {got}, want {want}')
print(f'test_inarg_copy: {len(cases)} cases, {fails} failures: {"FAIL" if fails else "PASS"}')
sys.exit(fails != 0)
