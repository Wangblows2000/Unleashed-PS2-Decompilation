// Family template: if the object at this+@N0@ exists and (force or func_@A0@(obj) != id): func_@A1@(this, id),
// then func_@A2@(obj, id, b, 0, t). Looks like "change animation/motion if different" (TENTATIVE); names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* obj);
extern "C" void func_@A1@(void* self, s32 id);
extern "C" void func_@A2@(void* obj, s32 id, s32 b, s32 c, f32 t);
extern "C" void func_@SELF@(u8* self, s32 id, s32 b, s32 force, f32 t) {
    if (*(void**)(self + @N0@)) {
        if (force || id != func_@A0@(*(void**)(self + @N0@))) {
            func_@A1@(self, id);
            func_@A2@(*(void**)(self + @N0@), id, b, 0, t);
        }
    }
}
