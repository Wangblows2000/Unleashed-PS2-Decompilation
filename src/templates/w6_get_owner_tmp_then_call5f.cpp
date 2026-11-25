// Family template: obj = func_@A0@(this); func_@A1@(obj + @N0@, D_@A2@) returns by value a 16-byte
// object of class C_@A3@ (vptr at +0xC, inline empty virtual destructor) that is discarded; then
// func_@A4@(obj, @N1@, 1, 0, 0, 0.2f). Meanings unknown (looks like a request/event with id @N1@).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A3@_TMP
#define DEF_C_@A3@_TMP
struct C_@A3@ {
    u8 unk0[0xC];
    virtual ~C_@A3@() {}
};
#endif
extern u8 D_@A2@[];
extern "C" u8* func_@A0@(void* self);
extern "C" C_@A3@ func_@A1@(void* p, u8* key);
extern "C" void func_@A4@(void* obj, s32 id, s32 a, s32 b, s32 c, f32 t);
extern "C" void func_@SELF@(void* self) {
    u8* obj = func_@A0@(self);
    func_@A1@(obj + @N0@, D_@A2@);
    func_@A4@(obj, @N1@, 1, 0, 0, 0.2f);
}
