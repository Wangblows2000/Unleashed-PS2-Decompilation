#!/bin/bash
# mks.sh PREFIX POOLFILE CURSORFILE N  -> Sonnet prompt
python3 -I - "$@" <<'P'
import sys
p,pf,cf,n=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4])
f=[l for l in open(pf).read().split('\n') if l]; c=int(open(cf).read())
L='; '.join(f[c:c+n]); open(cf,'w').write(str(c+n))
t=open('tools/session/singles_prompt_template.txt').read()
s=t.replace('__TARGETS__',L).replace('__P__',p).replace('__DEADLINE__',sys.argv[5] if len(sys.argv)>5 else '01:00 UTC').replace('max 4 attempts','max 5 attempts').replace('after 4 attempts','after 5 attempts')
s=s.replace('src/gameplay/h1_func_003D82C0.cpp.','src/gameplay/h1_func_003D82C0.cpp, src/gameplay/m_func_000E17D0.cpp, src/gameplay/m_func_0024F670.cpp, src/gameplay/m_func_003F5640.cpp. A ctor storing vtable address V verifies only if the class is named C_<V as 8 hex digits>; the matched function itself may be a C++ member/ctor if you pass --symbol <mangled name>. Where several targets share a shape, solve one and reuse.')
s=s.replace("list skipped as `0xADDR reason(<=6 words)`.","list skipped addresses only; at most 3 lines of new reusable patterns.")
open('/home/claude/vtool/h/%s.txt'%p,'w').write(s)
print(p, c, c+n, len(f))
P
