#!/bin/sh
# tests/translator/test_rules.py against a PATCHED translator copy (src/prof/patches/*.patch applied to a copy of
# tools/mips2c.py): the copy is loaded as module `mips2c` with __file__ = tools/mips2c.py (its relative paths resolve
# in the real tree), so test_rules.py and gamelink.py import it instead of the tree file.
# usage (from ports/dreamcast): tools/memguard.sh 1000 sh tests/asm_c/run_rules_patched.sh MIPS2C.py [TEST_RULES.py]
#   TEST_RULES.py: a patched copy of tests/translator/test_rules.py (default: the tree file)
#   GAMELINK=<gamelink.py>: a patched tools/gamelink.py copy, imported as `gamelink` the same way
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1 || true
python3 - "$1" "${2:-tests/translator/test_rules.py}" <<'PY'
import importlib.util, os, sys
port = os.getcwd(); patched, rules = sys.argv[1], sys.argv[2]
spec = importlib.util.spec_from_loader('mips2c', loader=None); m = importlib.util.module_from_spec(spec)
m.__file__ = os.path.join(port, 'tools', 'mips2c.py'); sys.modules['mips2c'] = m
exec(compile(open(patched).read(), m.__file__, 'exec'), m.__dict__)
if os.environ.get('GAMELINK'):   # patched tools/gamelink.py copy (e.g. src/prof/patches/argmask_proto.patch)
    sys.path.insert(0, os.path.join(port, 'tools'))
    gs = importlib.util.spec_from_loader('gamelink', loader=None); g = importlib.util.module_from_spec(gs)
    g.__file__ = os.path.join(port, 'tools', 'gamelink.py'); sys.modules['gamelink'] = g
    exec(compile(open(os.environ['GAMELINK']).read(), g.__file__, 'exec'), g.__dict__)
real = os.path.join(port, 'tests', 'translator', 'test_rules.py'); sys.argv = [real]
print(f'run_rules_patched: mips2c = {patched}, rules = {rules}, gamelink = {os.environ.get("GAMELINK", "tools/gamelink.py")}')
exec(compile(open(rules).read(), real, 'exec'), {'__name__': '__main__', '__file__': real, '__builtins__': __builtins__})
PY
