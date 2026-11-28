// Returns true when func_004D6850 rejects the word at +0x88 with a key chosen by bit 0 of the word at +0xCC: the pointer at +0xD4 or the inline bytes at +0xCD.
// Names unknown.
#include "common.h"
extern "C" int func_004D6850(void* a, void* b);
struct O { u8 p[0x88]; void* w88; u8 q[0xCC - 0x8C]; u32 wCC; u8 r[4]; void* wD4; };
extern "C" int func_003F5960(O* o) {
    void* k = (o->wCC & 1) ? o->wD4 : (void*)((u8*)o + 0xCD);
    return (func_004D6850(o->w88, k) != 0) ^ 1;
}
