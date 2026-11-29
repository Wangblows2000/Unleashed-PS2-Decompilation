#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { f32 m[16]; } __attribute__((aligned(16)));
struct G { char pad[4]; f32 f4; };
struct O { char pad[0x2E80]; char m2E80[0xC]; char m2E8C[0x10]; };
extern "C" {
void func_002516D0(O*, s32, M*);
void func_003EBA80(void*, s32, s32, s32);
s32 func_0024C580(O*, M*, char*);
void func_001FA3D0(M*, f32, f32, f32);
G* func_001EF220(O*);
C_0084A2C0 func_001F9D00(M*);
void func_001F9D70(M*, C_0084A2C0*);
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void (*)(), void*);
s32 func_002AF780(void*, int, void*, void*, int);
extern char D_0087C600[];
extern char D_00880FE0[];
extern void* D_00873234;
extern s8 D_00872CEC;
extern char D_007C7EA0[];
extern char D_007C7ED8[];
}
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00880FE0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0024B2D0(O* self, s32 kind, s32 v) {
    if (kind == 0) {
        s32 id = -1;
        s32 fl = 0;
        switch (v) {
        case 0: id = 0x14A; break;
        case 1: id = 0x14B; break;
        case 2: id = 0x146; fl = 1; break;
        }
        if (id == -1) return;
        M m;
        func_002516D0(self, fl, &m);
        func_002AF780(getS(), id, &m, self, 1);
    } else if (kind > 0 && kind < 11) {
        s32 hi = v >> 8;
        s32 lo = v & 0x7F;
        s32 idx = kind - 1;
        if (!(lo & 1)) {
            switch (lo / 2) {
            case 0: func_003EBA80(self->m2E8C, idx, 0, 0); break;
            case 1: func_003EBA80(self->m2E80, idx, 0, 0); break;
            }
        } else {
            switch (lo / 2) {
            case 0: func_003EBA80(self->m2E8C, idx, 1, hi); break;
            case 1: func_003EBA80(self->m2E80, idx, 1, hi); break;
            }
        }
    } else if (kind == 11) {
        M out;
        if (func_0024C580(self, &out, (v & 2) ? D_007C7EA0 : D_007C7ED8)) {
            M m2;
            func_001FA3D0(&m2, 0.45f, 0.45f, 0.45f);
            out.m[13] = func_001EF220(self)->f4;
            func_001F9D70(&m2, &func_001F9D00(&out));
            func_002AF780(getS(), 0x14A, &m2, self, 1);
        }
    }
}
