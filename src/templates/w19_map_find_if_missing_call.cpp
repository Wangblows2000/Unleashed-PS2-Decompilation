// Family template: find key in the map at self+N0 (end node at self+N1); if not found call func_@A1@(map, &key). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void** out, void* map, s32* key);
extern "C" void func_@A1@(void* map, s32* key);
extern "C" void func_@SELF@(u8* self, s32 key) {
    void* it;
    func_@A0@(&it, self + @N0@, &key);
    if (it == (void*)(self + @N1@)) func_@A1@(self + @N0@, &key);
}
