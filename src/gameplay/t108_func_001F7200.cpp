#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00517E30(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const void* p) { func_00517E30(this, p); }
    virtual ~C_0084A2C0() {} };
struct M64 { f32 m[16]; };
struct Q { f32 x, y, z, w; Q(const Q&); };
struct PB { char p0[0x24]; int f24; int f28; char p2C[4]; };
struct O { char p0[8]; char v8[0xC]; char q14[0x24]; u32 n38; f32 f3C; };
extern "C" int D_008711F0;
extern "C" void func_001FA0A0(M64*);
extern "C" Q func_00516E40(void*);
extern "C" void func_001F9E80(M64*, Q*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F9C80(const M64&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_00265B20(PB*, int, int, C_0084A2C0*);
extern "C" void func_0067EB10(void*, void*, int);
extern "C" void func_001F7680(void*, void*);
extern "C" void func_001F7200(void* self, O* o, char* arr, char* buf, u32* cnt, u32* bytes) {
    PB p;
    M64 m;
    C_0084A2C0 a;
    C_0084A2C0 b;
    if (arr) {
        func_001FA0A0(&m);
        Q q = func_00516E40(o->q14);
        func_001F9E80(&m, &q);
        func_000DB420(&a, C_0084A2C0(o->v8));
        for (int i = 0; i < o->n38; i++) {
            func_000DB420(&b, func_000ED300(a, func_0016F6D0(func_001F9C80(m), o->f3C * (f32)i)));
            func_00265B20(&p, 0x30, 0x10000001, &b);
            p.f28 = 0;
            p.f24 = D_008711F0;
            func_0067EB10(buf, &p, 0x30);
            func_001F7680(arr + i * 8, buf);
            buf += 0x30;
        }
        if (++D_008711F0 == 0) D_008711F0 = 1;
    }
    *cnt = o->n38;
    *bytes = o->n38 * 0x30;
}
