// Family template: state helper (state, owner): state+4=0; owner+@N0@=0; state+8=0; func_00278B10(owner, f32 +0x510,
// +0x514,+0x518); func_@A0@(owner,@N1@,1,1.0f,D_@A5@); func_@A1@(owner); vector temporary v (vptr C_00866548) copied
// from owner+0x520; v.y += D_@A6@; func_@A2@(owner,@N2@,1,&v); second copy; func_@A3@(owner,@N5@); owner u8 +@N3@=1;
// func_@A4@(owner,@N4@). TENTATIVE roles. 232 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F9760(void* self, const void* v);
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    C_00866548(const void* v) { func_001F9760(this, v); }
    virtual ~C_00866548() {}
};
extern "C" {
void func_00278B10(void* o, f32 x, f32 y, f32 z);
void func_@A0@(void* o, s32 a, s32 b, f32 f, f32 g);
void func_@A1@(void* o);
void func_@A2@(void* o, s32 a, s32 b, const C_00866548* v);
void func_@A3@(void* o, s32 a);
void func_@A4@(void* o, s32 a);
extern f32 D_@A5@;
extern f32 D_@A6@;
}
extern "C" void func_@SELF@(u32* self, u8* o) {
    self[1] = 0;
    *(u32*)(o + @N0@) = 0;
    self[2] = 0;
    func_00278B10(o, *(f32*)(o + 0x510), *(f32*)(o + 0x514), *(f32*)(o + 0x518));
    func_@A0@(o, @N1@, 1, 1.0f, D_@A5@);
    func_@A1@(o);
    C_00866548 v(o + 0x520);
    v.y = v.y + D_@A6@;
    func_@A2@(o, @N2@, 1, &v);
    C_00866548 w(o + 0x520);
    func_@A3@(o, @N5@);
    o[@N3@] = 1;
    func_@A4@(o, @N4@);
}
