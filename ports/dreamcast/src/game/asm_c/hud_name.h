/* Name of a numbered scene of the HUD: the text at a with one digit behind it. The original makes a string object of it (two allocations' work, two
 * copies) for every number at every update, only to look at its characters. */
#pragma once
#include "shared.h"
extern "C" u32 func_002173B0(u32, u32), func_00217440(u32, u32, u32), func_002178B0(u32, u32);
struct numbered {
    char s[24]; u32 n;
    explicit numbered(u32 a) { const char *p = (const char *)(uintptr_t)a; n = 0; while (n < sizeof s - 2 && p[n]) { s[n] = p[n]; n++; } s[n + 1] = 0; }
    u32 at(int i) { s[n] = (char)('1' + i); return (u32)(uintptr_t)s; }
};
