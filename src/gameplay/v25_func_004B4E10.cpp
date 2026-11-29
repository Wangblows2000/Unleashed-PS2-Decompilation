#include "common.h"
struct Self { char pad[0x678]; s16 mode; };
struct Inst { char pad[8]; void* p8; };
extern "C" Inst* D_00873264;
extern "C" char D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00898410[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002C1FC0(void* p, s32 a, s32 b);
extern "C" void func_004B56A0(Self* s);
extern "C" void* func_00420340();
extern "C" void* func_00420540(void* p);
extern "C" s32 func_004BD990();
extern "C" s32 func_004BDD20();
extern "C" s32 func_004BDA40();
extern "C" s32 func_004BE280();
extern "C" s32 func_0041FE80(void* p, s32 a, u16 id);
extern "C" void func_0041FDC0(void* p, s32 a, u16 id, s32 b);
inline void* mgr() { return func_00420540(func_00420340()); }
inline Inst* inst() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898410);
            D_00872C2C = 1;
        }
        D_00873264 = (Inst*)D_00874A00;
    }
    return D_00873264;
}
inline s16 curId(Self* s) {
    s16 m = s->mode;
    if (m == 0) return func_004BD990();
    if (m == 1) return func_004BDD20();
    if (m == 2) return func_004BDA40();
    if (m == 3) return func_004BE280();
    return 0;
}
inline s32 query(Self* s) {
    s16 m = s->mode;
    if (m == 0) { void* o = mgr(); return func_0041FE80(o, 0, func_004BD990()); }
    if (m == 1) { void* o = mgr(); return func_0041FE80(o, 1, func_004BDD20()); }
    if (m == 2) { void* o = mgr(); return func_0041FE80(o, 2, func_004BDA40()); }
    if (m == 3) { void* o = mgr(); return func_0041FE80(o, 3, func_004BE280()); }
    return 0;
}
inline bool step(Self* s, s32 k) {
    func_004B56A0(s);
    s32 r = query(s);
    if ((u32)(r - 1) < 2) {
        void* o = mgr();
        func_0041FDC0(o, k, curId(s), 3);
        return true;
    }
    return false;
}
extern "C" void func_004B4E10(Self* self) {
    s16 k = self->mode;
    if (k == 0) {
        step(self, 0);
    } else if (k == 1) {
        step(self, 1);
        func_002C1FC0(inst()->p8, 0x1E, 0);
    } else if (k == 2) {
        step(self, 2);
    } else if (k == 3) {
        step(self, 3);
    }
}
