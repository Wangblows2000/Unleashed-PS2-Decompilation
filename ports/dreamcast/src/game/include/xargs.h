/* Force-included by tools/gamelink.py only into decomp units that reference one of these names (targeted cache
 * invalidation: editing this list rebuilds those units, not every decomp unit).
   Translated callees that take stack arguments (args 9+), called from decomp units: route the decomp calls to the
 * GCC-ABI entries in src/platform/dc_xargs.c (translated code passes args 9+ in MIPS slots via dc_mips_argsp).
 * Only for functions whose linked definition is translated; a decomp definition of one of these names would now
 * be emitted as NAME__gcc and collide with dc_xargs.c at link time (visible, not silent). */
#define func_00226FC0 func_00226FC0__gcc
#define func_002AF480 func_002AF480__gcc
#define func_002C4CE0 func_002C4CE0__gcc
#define func_005076B0 func_005076B0__gcc
#define func_0051D070 func_0051D070__gcc
#define func_005388B0 func_005388B0__gcc
#define func_00553B30 func_00553B30__gcc
/* Translated callees linked under another symbol are called by that name (docs/ABI_AUDIT.md section 26):
 * std_exception_Destruct7_0022D050 passes 10 integer args to CForwardPathControllerSingleOffset_Construct 0x22D450
 * (asm unit; args 9-10 = Mtx* m, void* s read from 0xB0 / 0xB8 (sp) of its 0xB0 frame). */
#define CForwardPathControllerSingleOffset_Construct func_0022D450__gcc
/* C++ names aliased to one of the callees above in syms.ld (constructors, methods: a #define cannot rename them) are
 * pointed at the NAME__gcc entry by tools/gamelink.py: CC_00553B30::CC_00553B30 (13 args, src/sinit/func_0083E5D0.cpp). */
