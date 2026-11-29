#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" int func_002AF860(void*, int);
extern "C" void func_002AFA30(void*, int, void*);
extern "C" int func_002AF780(void*, int, void*, int, int);
extern "C" void func_001FA490(void*, const void*);
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00890C28[];
static inline char* inst() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890C28);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct M { f32 m[16]; M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(const M&);
extern "C" void func_001F9D70(M*, const C_0084A2C0&);
static inline void upd(M& m) { func_001F9D70(&m, func_001F9D00(m)); }
struct S37 {
    char pad0[0x4D0]; M m4D0; char pad510[0x594 - 0x510]; int x594; char pad598[0x5E4 - 0x598];
    int x5E4; int pad5E8; int h[32]; char pad66C[4]; M m[32];
};
extern "C" void func_00378AC0(S37* self) {
    int i;
    for (i = 0; i < 32; i++) {
        int* h = &self->h[i];
        if (*h < 0) continue;
        if (func_002AF860(inst(), *h)) {
            char* b = (char*)self + (i << 6);
            M* m = (M*)(b + 0x670);
            func_001F9D70(m, func_001F9D00(*m));
            func_002AFA30(inst(), *h, b + 0x670);
        } else {
            *h = -1;
        }
    }
    if (self->x5E4 % 10 != 0) return;
    for (int j = 0; j < 32; j++) {
        int* h = &self->h[j];
        if (*h >= 0) continue;
        char* b = (char*)self + (j << 6);
        *(M*)(b + 0x670) = self->m4D0;
        *h = func_002AF780(inst(), self->x594, b + 0x670, 0, 1);
        break;
    }
}
