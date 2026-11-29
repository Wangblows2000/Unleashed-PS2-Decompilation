#include "common.h"
struct T16 { int w[4]; };
class UnkVirt_00350B80 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); };
extern "C" UnkVirt_00350B80* func_001090D0(void*, int);
extern "C" UnkVirt_00350B80* func_00109540(void*, int);
extern "C" T16* func_001FE7A0(T16*, int, int);
extern "C" T16* func_001FE6E0(T16*);
extern "C" T16* func_001FE690(T16*);
extern "C" T16* func_001FE9D0(T16*, int, int);
extern "C" int func_001FEE70(T16*, T16*);
extern "C" void func_00350DB0(void*, int);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" int func_002AF780(void*, int, void*, int, int);
extern "C" void func_002AFBD0(void*, int);
extern "C" int D_00872F94;
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00886AC0[];
static inline char* inst() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00886AC0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_00350B80(char* self, int on) {
    T16 a, b, c, d;
    if (on) {
        UnkVirt_00350B80* o = func_001090D0(self, 0);
        T16* p = func_001FE7A0(&a, 9, 0);
        T16* q = func_001FE6E0(&b);
        o->v3(func_001FEE70(p, q));
        o = func_00109540(self, 0);
        p = func_001FE690(&c);
        q = func_001FE9D0(&d, 0x10, 0xF);
        o->v3(func_001FEE70(p, q));
    } else {
        func_001090D0(self, 0)->v3(D_00872F94);
        func_00109540(self, 0)->v3(D_00872F94);
    }
    if (on) {
        func_00350DB0(self, 1);
        if (*(int*)(self + 0x1A0) == -1) {
            *(int*)(self + 0x1A0) = func_002AF780(inst(), 0x11B, self + 0xC0, 0, 0);
        }
    } else {
        func_00350DB0(self, 0);
        if (*(int*)(self + 0x1A0) != -1) {
            func_002AFBD0(inst(), *(int*)(self + 0x1A0));
            *(int*)(self + 0x1A0) = -1;
        }
    }
}
