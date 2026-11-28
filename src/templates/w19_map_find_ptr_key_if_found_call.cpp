// Family template: find key (passed by value as a2) in the map at +0x1C (end node at +0x20); if found call func_@A1@(node->0x18). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void** out, void* map, s32 key);
extern "C" void func_@A1@(void* v);
struct W19S_@SELF@ { u8 pad[0x1C]; u8 map[4]; u8 end[4]; };
extern "C" void func_@SELF@(W19S_@SELF@* self, s32 key) {
    void* it;
    func_@A0@(&it, self->map, key);
    if (it != (void*)self->end) func_@A1@(*(void**)((u8*)it + 0x18));
}
