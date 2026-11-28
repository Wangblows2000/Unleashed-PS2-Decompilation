// Family template: find key in the map member at +4 (end node at +8); if found call func_@A1@(node->0x10, x). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void** out, void* map, s32* key);
extern "C" void func_@A1@(void* v, void* x);
struct W19S_@SELF@ { u32 pad; u8 map[4]; u8 end[4]; };
extern "C" void func_@SELF@(W19S_@SELF@* self, s32 key, void* x) {
    void* it;
    func_@A0@(&it, self->map, &key);
    if (it != (void*)self->end) func_@A1@(*(void**)((u8*)it + 0x10), x);
}
