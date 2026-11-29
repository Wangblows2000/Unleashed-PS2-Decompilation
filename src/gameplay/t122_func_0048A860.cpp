#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M40 { char b[0x40]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898170[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 a, s32 b, s32 c, s32 d);
void func_0048ADA0(void* self, s32 n);
void func_001FA490(M40* d, const void* s);
C_0084A2C0 func_001F9D00(const M40* m);
C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
void func_001F9D70(M40* m, const C_0084A2C0& v);
void func_001FA500(M40* o, const void* a, const M40* b);
void func_001F9EC0(M40* m, s32 a);
void func_001FA090(M40* m, f32 x, f32 y, f32 z);
void func_002AFA30(void* m, s32 id, M40* mtx);
void func_002AFBD0(void* m, s32 id);
void func_0020EF40(void* a, void* b, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00898170);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0048A860(char* self) {
    if (*(f32*)(self + 0x42C) < *(f32*)(self + 0x430)) {
        if (*(s32*)(self + 0x428)) {
            if (*(s32*)(self + 0x438) < 0) {
                *(s32*)(self + 0x438) = func_002AF780(GetMgr(), 0x68, 0, 0, 0);
            }
            *(s32*)(self + 0x428) = 0;
            func_0048ADA0(self, 0);
            func_0048ADA0(self, 1);
        }
        M40 m;
        func_001FA490(&m, self + 0x3A0);
        func_001F9D70(&m, func_000ED300(func_001F9D00(&m), *(C_0084A2C0*)(self + 0x440)));
        M40 m2;
        func_001FA500(&m2, self + 0x360, &m);
        f32 s = 3.0f * (1.0f + (*(f32*)(self + 0x450) - 0.5f));
        func_001F9EC0(&m2, -0x4000);
        func_001FA090(&m2, s, s, s);
        func_002AFA30(GetMgr(), *(s32*)(self + 0x438), &m2);
        func_0020EF40(self + 0x31C, self + 0x1A0, 1.0f);
    } else {
        if (*(s32*)(self + 0x438) >= 0) {
            func_002AFBD0(GetMgr(), *(s32*)(self + 0x438));
            *(s32*)(self + 0x438) = -1;
        }
        *(s32*)(self + 0x42C) = 0;
        *(s32*)(self + 0x428) = 1;
        *(s32*)(self + 0x424) = 1;
    }
}
