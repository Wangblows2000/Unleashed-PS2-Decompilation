// Family template (TENTATIVE): extended w9_change_anim_if_differs: if obj = this->unk@N0@ exists and (force or
// func_@A0@(obj) != id): if func_@A0@(obj) then unk@N1@ = func_@A0@(obj); func_@A1@(this, id); t = 1.0f when unk@N1@
// is 7 or 8; func_@A2@(obj, id, b, 0, t). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* obj);
extern "C" void func_@A1@(void* self, s32 id);
extern "C" void func_@A2@(void* obj, s32 id, s32 b, s32 c, f32 t);
extern "C" void func_@SELF@(u8* self, s32 id, s32 b, s32 force, f32 t) {
    if (*(void**)(self + @N0@)) {
        if (force || id != func_@A0@(*(void**)(self + @N0@))) {
            if (func_@A0@(*(void**)(self + @N0@))) {
                *(s32*)(self + @N1@) = func_@A0@(*(void**)(self + @N0@));
            }
            func_@A1@(self, id);
            if (*(s32*)(self + @N1@) == 7 || *(s32*)(self + @N1@) == 8) {
                t = 1.0f;
            }
            func_@A2@(*(void**)(self + @N0@), id, b, 0, t);
        }
    }
}
