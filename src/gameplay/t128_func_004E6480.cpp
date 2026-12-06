#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} void func_001F9840(f32, f32, char*); f32 func_001F93A0(); };
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC { SpCB* pi; SC(const SC& r) : pi(r.pi) { if (pi) ++pi->use; } ~SC() { if (pi) pi->release(); } };
struct SP { void* px; SC pn; };
extern f32 D_008739A4;
extern char* D_008727E8;
extern char* D_008727E4;
extern "C" char D_007C2DD0[];
extern "C" char* func_00164070();
extern "C" f32 func_00164080(char*);
extern "C" int func_00182E50(char*);
extern "C" void func_001856D0(char*, int);
extern "C" void func_001856E0(char*, int);
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" SP func_00163F10(f32, char*, const CO_000DCC90_000D2760&);
extern "C" f32* func_0016EF40(char*);
extern "C" CVector func_00190210(char*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" void func_001832D0(char*, const CVector&);
extern "C" void func_0016E2C0(char*, int);
extern "C" void func_00191E00(char*);
extern "C" void func_002D62C0(char*, int);
extern "C" CVector func_00183250(char*);
extern "C" f32 func_0017F480(char*);
extern "C" void func_0018FDB0(f32, char*);
extern "C" void func_0016E760(char*, const CO_000DCC90_000D2760&);
static inline f32 F(int h, int id) {
    int a;
    f32 b;
    if (func_00167510(h, &a, &b, id)) return b * func_00167660(a);
    return D_008739A4;
}
extern "C" void CSonicStateDamageFreeze_vfunc07(char* self) {
    char* p = func_00164070();
    if (*(u8*)(self + 0x70)) {
        if (*(u8*)(self + 0x68)) {
            if (func_00182E50(p)) {
                func_001856D0(p, 0x48);
                *(u8*)(self + 0x68) = 0;
            }
            f32 lim = F(*(int*)(p + 0x114), 0x2F);
            if (func_00164080(self) > lim) {
                CO_000DCC90_000D2760 s(D_008727E8);
                SP r = func_00163F10(0.0f, self, s);
            }
        } else {
            f32 v = *(f32*)(self + 0x6C) - *func_0016EF40(p);
            *(f32*)(self + 0x6C) = v;
            if (v <= 0.0f) *(u8*)(self + 0x70) = 0;
        }
    } else if (!*(u8*)(self + 0x71)) {
        func_001856E0(p, 0x48);
        func_001832D0(p, func_0016F6D0(6.0f, func_0016FF70(func_001F93C0(func_00190210(p)))));
        func_0016E2C0(p, 0x38);
        *(u8*)(self + 0x71) = 1;
        func_00191E00(p);
        func_002D62C0(p + 0x3FC, 0x14);
    } else {
        {
            CVector t = func_00183250(p);
            t.func_001F9840(16.5f, func_0017F480(p), D_007C2DD0);
            func_001832D0(p, t);
        }
        if (func_00183250(p).func_001F93A0() < 0.1f) {
            func_0018FDB0(F(*(int*)(p + 0x114), 0x70), p);
            CO_000DCC90_000D2760 s(D_008727E4);
            func_0016E760(p, s);
        }
    }
}
/* CSonicStateDamageFreeze_vfunc07 was func_004E6480 (address 0x004E6480); evidence: analysis/naming/names.csv */
