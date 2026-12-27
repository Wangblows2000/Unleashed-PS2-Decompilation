/* The game's counted handle {table, node}; node {value, table, count + 8, deleter + 0xC, kind + 0x10}: what 0x286430, 0x2862A0, 0x286560 and
 * 0x2865A0 share. The callees get every argument the original's registers hold at the call (docs/ABI_AUDIT.md, 0x2862A0). */
#ifndef HANDLE_H
#define HANDLE_H
#pragma GCC optimize("Os")
#include "hk_call.h"
extern "C" u32 func_002862A0(u32);
static __attribute__((noinline)) void *fun(u32 w) { return target(U32(w)); }   /* rare: the memo look-up once a file */
IN void unhand(u32 n) { const u32 c = U32(n + 8) - 1; if (__builtin_expect(c != 0, 1)) U32(n + 8) = c; else func_002862A0(n); }
IN void rehand(u32 h, u32 v) {   /* the handle takes the value v, 0: none */
    const u32 n = U32(h + 4);
    if (n) { if (U32(n) == v) return; unhand(n); U32(h + 4) = 0; }   /* cleared after the release, as the original */
    if (v) { const u32 m = ((fn3)fun(U32(h) + 12))(h, v, 0); U32(h + 4) = m; U32(m) = v; const u32 k = U32(h + 4); U32(k + 8) = U32(k + 8) + 1; }
}
#endif
