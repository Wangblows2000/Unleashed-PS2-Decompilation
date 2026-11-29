"""mks2.py PREFIX POOLFILE CURSORFILE N DEADLINE -> worker prompt /home/claude/vtool/h/PREFIX.txt
Pool lines: '0xADDR size' (main ELF) or 'MODULE 0xADDR size' (overlay, one module per list)."""
import sys, subprocess
p, pf, cf, n, dl = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4]), sys.argv[5]
f = [l for l in open(pf).read().split('\n') if l]
try: c = int(open(cf).read())
except FileNotFoundError: c = 0
sel = f[c:c + n]; open(cf, 'w').write(str(c + n))
t = open('tools/session/singles_prompt_template.txt').read().replace('__DEADLINE__', dl)
t = t.replace('src/gameplay/h1_func_003D82C0.cpp.', 'src/gameplay/h1_func_003D82C0.cpp, src/gameplay/m_func_000E17D0.cpp, src/gameplay/m_func_0024F670.cpp, src/gameplay/m_func_003F5640.cpp. A ctor storing vtable address V verifies only if the class is named C_<V as 8 hex digits>; the matched function itself may be a C++ member/ctor if you pass --symbol <mangled name>. Where several targets share a shape, solve one and reuse.')
t = t.replace("list skipped as `0xADDR reason(<=6 words)`.", "list skipped addresses only; at most 3 lines of new reusable patterns.")
mods = {l.split()[0] for l in sel if len(l.split()) == 3}
L = '; '.join(' '.join(l.split()[-2:]) for l in sel)
t = t.replace('__TARGETS__', L)
t = t.replace(' Near-miss example (9/12, only addu operand order left): /home/claude/vtool/h/hint_vec3_001F9C50.cpp.', '')
if mods:
    m = mods.pop(); assert not mods
    t = t.replace('Per function:', 'All targets are in overlay module %s: add `--module %s` to every show_asm.py and match_function.py call (evidence is written as analysis/matches/%s_0xADDR.json). Overlay vtables live in main-ELF data. Name sources src/overlays/__P___func_XXXXXXXX.cpp instead of src/gameplay/.\n\nPer function:' % (m, m, m.split('/')[-1].split('.')[0]))
    t = t.replace('src/gameplay/__P___', 'src/overlays/__P___')
    t = t.replace('Only create src/gameplay/', 'Only create src/overlays/')
if len(sys.argv) > 6 and sys.argv[6] == 'MULTIRANGE':
    t = t.replace('Per function:', 'These inventory rows span several Ghidra address ranges (jump tables or out-of-line blocks Ghidra did not join). SIZE below is the whole contiguous span from the entry address and was checked to contain no other function prologue. If the span is one function, compare and record with that SIZE. If it holds a tail-call `j` stub plus a separate leaf function after nop padding (leaf functions have no prologue), match each function on its own at its true size and say so in the report.\n\nPer function:')
t = t.replace('__P__', p)
open('/home/claude/vtool/h/%s.txt' % p, 'w').write(t)
print(p, c, c + len(sel), len(f))
