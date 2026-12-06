#include "common.h"
struct M { f32 m[16]; };
extern "C" M D_0089C6E0;
extern "C" M Matrix4_Multiply(const M&, const M&);
extern "C" void func_00536A60(int, const M&);
extern "C" void func_0052F940(u32*, int);
extern "C" void func_0052CF60(u32*);
extern "C" void func_0052F570(u32*, int, M*);
extern "C" void func_0052CD10(u32*, M*);
extern "C" void func_0052C140(u32* self, int a, M* tab, int idx) {
    if (idx != -1) {
        func_00536A60(1, Matrix4_Multiply(D_0089C6E0, tab[idx]));
        u32 m = *self;
        if (m & 0xFF0000) {
            func_0052F940(self, a);
        } else {
            switch (m) {
            case 0:
            case 0x100:
            case 0x200:
                func_0052CF60(self);
                break;
            }
        }
    } else {
        func_00536A60(1, D_0089C6E0);
        u32 m = *self;
        if (m & 0xFF0000) {
            func_0052F570(self, a, tab);
        } else {
            switch (m) {
            case 0:
            case 0x100:
            case 0x200:
                func_0052CD10(self, tab);
                break;
            }
        }
    }
}
