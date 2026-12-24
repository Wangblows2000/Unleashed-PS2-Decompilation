#!/usr/bin/env python3
"""Weak-undefined symbols in the game ELF must be reviewed (2026-12-21).

A weak reference that nothing defines resolves to address 0. Calling it behind `if (f)` is fine; reading it as data
(a hook pointer variable, a table) is a TLB miss at 0 under the MMU. tex-b57 3ea9e544 faulted on the first ncf batch of
every level that way: dc_sd_iv_hook, defined only in DC_SD_TEST host/test builds, was read unguarded in
dc_vu1_native2.c. Test gates build with DC_SD_TEST, so only the game link shows it.

Every weak-undefined name in the linked ELF must be listed in ALLOWED with the guarded use that makes it safe; a new
one fails the link until it is reviewed (guard it, or compile the reference only into the build that defines it).
"""
import os, subprocess, sys

ALLOWED = {
    'dc_bad_call_hook': 'dc_mips_rt.c: if (dc_bad_call_hook) dc_bad_call_hook(a0); defined by dc_sqcheck.c (SQCHECK=1)',
    'dc_null_call_hook': 'dc_mips_rt.c: if (dc_null_call_hook) ...; defined by dc_watchsw.c / dc_dbgring.c (dev tools)',
    'gprof_init': 'KOS startup, called only if defined',
    'dc_crumb': 'DC_CRUMB() macro: if (dc_crumb) dc_crumb(...); defined by dc_crumb.c (dev builds only)',
    'dc_prof_dump': 'dc_vmem.c: if (dc_prof_dump) ...calloc; defined by src/prof (PROF=1 only)',
    'dc_perf_slow': 'dc_gfx_policy.c: if (dc_perf_slow) dc_perf_slow(t); defined by src/prof/dc_hud.c (dev builds only)',
    'dc_prof_stk_report': 'dc_gfx_policy.c / dc_stackguard.c: if (dc_prof_stk_report) ...; defined by src/prof (PROF=1 only)',
    'dc_cold_file_missed': 'dc_vmem.c: if (dc_cold_file_missed) ...; defined by dc_cold.c (not with NOSTATS=1)',
    '__register_frame_info': 'GCC crtstuff, tested before use; defined by libgcc only when something throws (dc_cxxrt.c: nothing does)',
    '__deregister_frame_info': 'GCC crtstuff, tested before use',
    '_ITM_deregisterTMCloneTable': 'GCC crtstuff, tested before use',
    '_ITM_registerTMCloneTable': 'GCC crtstuff, tested before use',
}


def weak_undef(elf, nm='sh-elf-nm', pfx='_'):
    out = subprocess.run([nm, elf], capture_output=True, text=True, check=True).stdout
    names = set()
    for l in out.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] in ('w', 'v'):
            n = p[1]
            names.add(n[len(pfx):] if pfx and n.startswith(pfx) else n)
    return names


if __name__ == '__main__':
    found = weak_undef(sys.argv[1], os.environ.get('WEAK_UNDEF_NM', 'sh-elf-nm'), os.environ.get('WEAK_UNDEF_PREFIX', '_'))
    bad = sorted(found - set(ALLOWED))
    if bad:
        print(f'weak_undef: {len(bad)} unreviewed weak-undefined symbol(s) in {sys.argv[1]} (address 0 at run time): '
              f'{" ".join(bad)}\n  guard every use, or compile the reference only into the build that defines it; '
              'then list it in tools/weak_undef.py ALLOWED with the guarded use', file=sys.stderr)
        sys.exit(1)
    print(f'weak_undef: {len(found)} weak-undefined symbol(s), all reviewed')
