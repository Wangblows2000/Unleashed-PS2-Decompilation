#!/usr/bin/env python3
"""run_patched.py PATCHED.py REAL.py [args...] -- run a patched copy of a tools/ script as if it were REAL.py
(__file__, sys.path[0] and sys.argv[0] point at the real script, so its relative paths and sibling imports resolve
in the real tree). Used to test translator patches (src/prof/patches/) without editing lead-owned files.
Sibling imports of the patched script itself (e.g. argmask.py's `import mips2c`) can be redirected with
RUN_PATCHED_MODULES=name=path[,name=path]."""
import importlib.util, os, sys

patched, real = sys.argv[1], os.path.abspath(sys.argv[2])
for spec in filter(None, os.environ.get('RUN_PATCHED_MODULES', '').split(',')):
    name, path = spec.split('=', 1)
    s = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(s); m.__file__ = os.path.join(os.path.dirname(real), name + '.py')
    sys.modules[name] = m; s.loader.exec_module(m)
sys.argv = [real] + sys.argv[3:]
sys.path.insert(0, os.path.dirname(real))
code = compile(open(patched).read(), real, 'exec')
exec(code, {'__name__': '__main__', '__file__': real, '__builtins__': __builtins__})
