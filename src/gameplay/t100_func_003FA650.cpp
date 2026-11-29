#include "common.h"
struct V { f32 x, y, z; };
struct M { f32 m[16]; };
extern "C" void func_00521110(M* m, f32 x, f32 y, f32 z);
extern "C" void func_0039CCF0(void* a, s32 b, M* m, void* d);
extern "C" void func_00518040(void* out, M* m, void* v);
extern "C" void func_003FA650(void* p0, void* o1, void* o2, void* o3, void* o4, void* t1, void* t2,
                              s32* t3, char* p9, f32* p10) {
    V a;
    V b;
    V c;
    V z;
    M mA;
    M mB;
    M mC;
    M mD;
    M s;
    {
        char* p = (char*)&z;
        u32 n = 12;
        if (p) {
            do {
                *p = 0;
                n--;
                p++;
            } while (n);
        }
    }
    if (p10) {
        func_00521110(&s, p10[0], p10[1], p10[2]);
    } else {
        func_00521110(&s, 1.0f, 1.0f, 1.0f);
    }
    func_0039CCF0(t2, t3[0], &mA, t1);
    func_0039CCF0(t2, t3[0], &mB, t1);
    func_0039CCF0(t2, t3[0], &mC, t1);
    func_0039CCF0(t2, t3[1], &mD, t1);
    func_00518040(&a, &s, p9);
    func_00518040(&b, &s, p9 + 0xC);
    func_00518040(&c, &s, p9 + 0x18);
    func_00518040(o1, &mA, &a);
    func_00518040(o2, &mB, &b);
    func_00518040(o3, &mC, &c);
    func_00518040(o4, &mD, &z);
}
