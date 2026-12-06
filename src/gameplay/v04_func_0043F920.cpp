#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct Qt { f32 x, y, z, w; };
struct Mt { f32 m[16]; };
struct Obj {
    CVector p0;
    CVector p10;
    CVector p20;
    char pad30[0x10];
    CVector p40;
    CVector p50;
    u8 init; char pad61[0xF];
    f32 a70;
    f32 a74;
    f32 a78;
    f32 a7C;
    CVector p80;
    char pad90[8];
    f32 a98;
    f32 a9C;
};
struct Cfg { char pad[0x6F8]; s32 enabled; };
extern "C" Cfg* D_00872CE8;
extern "C" void* func_00170A40(void* p);
extern "C" Qt func_001F8AC0(const CVector& axis, s32 ang);
extern "C" void func_001F8A30(Mt* r, const Qt& q);
extern "C" void func_001FA500(Mt* r, const Mt& a, const Mt& b);
extern "C" CVector func_001FA590(const Mt& m, const CVector& v);
extern "C" CVector func_0016FF70(const void* p);
extern "C" CVector func_001FA620(const Mt& m, const CVector& v);
extern "C" CVector func_000DB420(CVector* d, const CVector& s);
extern "C" CVector func_001F9510(const CVector& a, const CVector& b, f32 t);
extern "C" CVector func_0016F6D0(const CVector& a, f32 s);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" void func_001E6E80(void* r, CVector* a, CVector* b, CVector* c, f32* s);
extern "C" void func_0043F920(void* a0, Obj* o, const CVector& base, const CVector& ax1,
                              const void* src, const CVector& ax2, s32 flag) {
    void* r = func_00170A40(a0);
    if (D_00872CE8->enabled) {
        Mt m1;
        func_001F8A30(&m1, func_001F8AC0(ax1, (s32)(182.044449f * o->a70)));
        Mt m2;
        func_001F8A30(&m2, func_001F8AC0(ax2, (s32)(182.044449f * o->a74)));
        Mt m;
        func_001FA500(&m, m2, m1);
        CVector off = func_001FA590(m, o->p80);
        CVector v1 = func_001FA620(m, func_0016FF70(src));
        CVector v2 = func_001FA620(m, ax2);
        if (!o->init) {
            o->init = 1;
            func_000DB420(&o->p40, v1);
            func_000DB420(&o->p50, v2);
        } else {
            func_000DB420(&v1, func_001F9510(o->p40, v1, o->a98));
            func_000DB420(&v2, func_001F9510(o->p50, v2, o->a9C));
            func_000DB420(&o->p40, v1);
            func_000DB420(&o->p50, v2);
        }
        func_000DB420(&o->p0, func_000ED300(func_000ED300(base, func_0016F6D0(v1, o->a7C)), off));
        func_000DB420(&o->p20, v2);
        func_000DB420(&o->p10, func_000ED300(base, off));
        if (flag) {
            f32 s = 0.0174532887f * o->a78;
            func_001E6E80(r, &o->p10, &o->p0, &o->p20, &s);
        }
    }
}
