#include "common.h"
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
extern "C" void func_001FA490(void*, const void*);
struct M { f32 m[16]; M(const M& o) { func_001FA490(this, &o); } };
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct El { C_0084A2C0 a; C_0084A2C0 b; char p20[0x70 - 0x20]; };
struct P {
    s32 n; char p4[0xC]; El head; El* arr;
    El* at(int i) { El* e; if (i == -1) e = &head; else e = &arr[i]; return e; }
};
extern "C" {
extern f32 D_00872098;
extern s8 D_008736AC;
extern f32 D_008736A8;
Q func_001F8AC0(const C_0084A2C0&, int);
void func_001F9E80(M*, const Q&);
C_0084A2C0 func_001F9C80(const M&);
C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
void func_001F92E0(C_0084A2C0*, const C_0084A2C0&);
void func_00435A50(char*, int);
C_0084A2C0 func_001F9D00(void*);
C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
void func_00434200(P*);
void func_00434080(P*, void*);
}
extern "C" void func_00435530(char* s) {
    if (*(u32*)(s + 0x264) < 2) {
        f32 t = *(f32*)(s + 0x268);
        if (!(t <= 0.0f)) {
            t -= *(f32*)(s + 0x26C);
            *(f32*)(s + 0x268) = t;
            if (t < 0.0f) *(f32*)(s + 0x268) = 0.0f;
            if (!D_008736AC) {
                D_008736A8 = 180.0f - D_00872098;
                D_008736AC = 1;
            }
            f32 ang;
            if (*(u32*)(s + 0x264) == 0) ang = D_00872098;
            else ang = D_008736A8;
            M m(*(M*)(s + 0xC0));
            Q r = func_001F8AC0(C_0084A2C0(1.0f, 0.0f, 0.0f), (int)(182.04443f * ang));
            func_001F9E80(&m, r);
            f32 k = *(f32*)(s + 0x268);
            C_0084A2C0 b = func_0016F6D0(func_001F9C80(m), k);
            P* p = *(P**)(s + 0x260);
            int n = p->n;
            int j = n - 1;
            if (j < n) func_001F92E0(&p->at(j)->b, b);
        } else {
            func_00435A50(s, 0);
        }
    }
    P* p = *(P**)(s + 0x260);
    func_000DB420(&p->head.a, func_001F9D00(s + 0xC0));
    for (int i = 0; i < p->n; i++) {
        p->at(i)->b.y -= 0.1f;
        C_0084A2C0& bb = p->at(i)->b;
        func_001F92E0(&p->at(i)->a, bb);
    }
    func_00434200(p);
    func_00434080(p, s + 0xC0);
}
