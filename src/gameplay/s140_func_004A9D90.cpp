#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C2570(void*);
extern "C" void func_002C07B0(void*);
extern "C" void func_000D6700(void*);
extern "C" void func_000D6BF0(void*);
extern "C" void func_005396D0(void*, void*, int, int);
extern "C" void func_004A9CE0(void*);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*);
extern "C" void func_000FD0C0(void*);
extern "C" void CsdCursor_Destruct(void*, int);
extern "C" void func_00222E30(void*, int);
extern "C" void func_0031B510(void*, int);
extern "C" void func_000E2C20(void*, int);
extern "C" char D_00874A00[];
extern "C" char D_008983D0[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
struct Inst { int pad[2]; void* f8; };
static inline Inst* I() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008983D0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Inst*)D_00873264;
}
class C_Unk4A9D90 { public: char pad[0x10]; virtual ~C_Unk4A9D90() {} };
static inline void dd(C_Unk4A9D90* t) { if (t) delete t; }
extern "C" char* func_004A9D90(char* s, s16 n) {
    if (s) {
        char* p = *(char**)(s + 0x58C);
        if (p) {
            *(u16*)(p + 4) |= 1;
            *(char**)(s + 0x58C) = 0;
        }
        C_Unk4A9D90* a = *(C_Unk4A9D90**)(s + 0x590);
        if (a) {
            delete a;
            *(void**)(s + 0x590) = 0;
        }
        func_002C07B0(I()->f8);
        if (s + 0x268) {
            char* q = *(char**)(s + 0x554);
            *(u16*)(q + 4) |= 1;
            func_000D6700(*(void**)(s + 0x518));
            func_005396D0(s + 0x268, (void*)func_004A9CE0, 0x30, 0xE);
        }
        func_005396D0(s + 0x210, (void*)CSDLIB_RCPtr_CSDLIB_CTexList_Destruct, 0x18, 3);
        func_005396D0(s + 0x18C, (void*)func_000FD0C0, 0x2C, 3);
        CsdCursor_Destruct(s + 0x138, -1);
        func_00222E30(s + 0x128, -1);
        func_0031B510(s + 0x124, -1);
        func_000E2C20(s, -1);
        if (n > 0) func_000D6BF0(s);
    }
    return s;
}
