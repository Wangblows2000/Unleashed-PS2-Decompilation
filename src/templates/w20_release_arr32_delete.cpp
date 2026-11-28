// Family template: func_@A0@(self + @N2@); for (i < word[@N0@]) func_@A1@(arr + i*32) where arr = ptr[@N1@]; if (arr)
// { __destroy_new_array(arr, func_@A2@); ptr[@N1@] = 0; }. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void __destroy_new_array(void* p, void* d);
extern "C" void func_@A2@();
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N2@);
    for (u32 i = 0; i < *(u32*)(self + @N0@); i++) func_@A1@(*(u8**)(self + @N1@) + i * 32);
    if (*(u8**)(self + @N1@)) { __destroy_new_array(*(u8**)(self + @N1@), (void*)func_@A2@); *(u8**)(self + @N1@) = 0; }
}
