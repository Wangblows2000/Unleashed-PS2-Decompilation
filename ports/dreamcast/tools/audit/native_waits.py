#!/usr/bin/env python3
"""Native KOS waits an EE thread can block in (docs/ABI_AUDIT.md section 31).

src/platform/dc_ps2k_thread.c keeps the EE CPU token while the token holder blocks in a NON-mutex KOS wait (sem / cond /
genwait), so lower EE priorities never run where the EE would not run them. That is deadlock-free only if no such wait
can depend on an EE thread that is waiting for the token: every one must be signalled by an IRQ, a timeout or a non-EE
KOS thread (disc reader, IOP model, INTC dispatcher), or run on a non-EE thread only. Mutex waits are exempt (the token
is handed to the owner) and so are thd_sleep (timeout) and thd_pass (a yield, not a wait).

Every wait call in src/ (C / C++, dc_ps2k_thread.c's own gate waits excluded) must have a row in
tools/audit/native_waits.txt:  <file> <function> <object> <signaller class> <signaller / why>
FAIL: a wait site without a row (classify it: who signals the object?); WARN: a row whose site no longer exists.
usage: native_waits.py [--root PORT] [--table FILE]"""
import os, re, sys

WAIT = re.compile(r'\b(sem_wait_timed|sem_wait|cond_wait_timed|cond_wait|genwait_wait|thd_join|rwsem_read_lock|rwsem_write_lock)\s*\(')
FUNC = re.compile(r'^(?!(?:if|for|while|switch|return|else|do)\b)(?:[A-Za-z_][\w \t\*"]*?[\s\*])?([A-Za-z_]\w*)\s*\(([\w]*)(?!.*;\s*$)')   # definition head at column 0
CLASSES = {'irq', 'kos-thread', 'timeout', 'non-ee'}
SKIP = {'src/platform/dc_ps2k_thread.c'}


def first_arg(s, i):   # text of the first call argument starting at s[i] (balanced parentheses)
    d, j = 0, i
    while j < len(s):
        c = s[j]
        if c == '(':
            d += 1
        elif c == ')':
            if d == 0:
                break
            d -= 1
        elif c == ',' and d == 0:
            break
        j += 1
    return s[i:j]


def sites(root):
    out = []
    for d, _, fs in os.walk(os.path.join(root, 'src')):
        for f in sorted(fs):
            if not f.endswith(('.c', '.cpp', '.h', '.cc')):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, root)
            if rel in SKIP:
                continue
            fn = '-'
            for line in open(p, errors='replace'):
                m = FUNC.match(line)
                if m:
                    fn = m.group(1) + (f'({m.group(2)})' if m.group(1).isupper() and m.group(2) else '')   # IMP(sifcmd_22)
                s = line.split('//')[0]
                if s.lstrip().startswith(('*', '/*')):
                    continue
                for w in WAIT.finditer(s):
                    obj = re.sub(r'\s+', '', first_arg(s, w.end())) or '-'
                    out.append((rel, fn, obj, w.group(1)))
    return out


def main():
    a = sys.argv[1:]
    root = a[a.index('--root') + 1] if '--root' in a else os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    table = a[a.index('--table') + 1] if '--table' in a else os.path.join(root, 'tools', 'audit', 'native_waits.txt')
    rows = {}
    for n, line in enumerate(open(table), 1):
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        f = line.split(None, 4)
        if len(f) < 5 or f[3] not in CLASSES:
            print(f'FAIL {table}:{n}: malformed row (need: file function object class why; class in {sorted(CLASSES)})')
            rows[('?', n)] = None
            continue
        rows[(f[0], f[1], f[2])] = f[3]
    fails = sum(1 for k in rows if k[0] == '?')
    seen = set()
    for rel, fn, obj, call in sites(root):
        k = (rel, fn, obj)
        seen.add(k)
        if k in rows:
            print(f'ok   {rel} {fn} {call}({obj}) [{rows[k]}]')
        else:
            fails += 1
            print(f'FAIL {rel} {fn} {call}({obj}): unclassified native wait (who signals it? add a row to native_waits.txt)')
    for k, c in rows.items():
        if k[0] != '?' and k not in seen:
            print(f'WARN stale row {" ".join(k)} [{c}]: no such wait site')
    print(f'native_waits: {len(seen)} sites, {fails} failures')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
