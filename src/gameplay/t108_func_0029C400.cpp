#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SP {
    void* px; SpCB* pn;
    ~SP() {
        if (pn) pn->release();
    }
};
struct V12 { int a, b, c; };
extern "C" f32 D_00873194;
extern "C" void* D_00871424;
extern "C" void* D_00871420;
extern "C" void func_000DCC90(V12*, void*);
extern "C" void func_000D2760(V12*, int);
extern "C" char* func_00164070(void*);
extern "C" int func_00182E50(void*);
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00188110(void*);
extern "C" void func_0016E760(void*, V12*);
extern "C" f32 func_0016E3B0(void*);
extern "C" f32 func_0016E450(void*);
extern "C" void func_001DC4E0(void*, int);
extern "C" int func_001DB6B0(void*, void*);
extern "C" int func_0016E260(void*);
extern "C" SP func_00163F10(void*, V12*, f32);
extern "C" void func_00176D90(void*);
extern "C" void func_0029C400(char* self) {
    char* o = func_00164070(self);
    if (func_00182E50(o)) {
        int i;
        f32 f;
        f32 lim;
        if (func_00167510(*(void**)(o + 0x114), &i, &f, 0x105) != 0) {
            lim = f * func_00167660(i);
        } else {
            lim = D_00873194;
        }
        if (func_00188110(o) < lim) {
            V12 t; func_000DCC90(&t, D_00871424); func_0016E760(o, &t); func_000D2760(&t, -1);
            return;
        }
    }
    if (*(u8*)(self + 0x70) == 0) {
        f32 a = func_0016E3B0(o);
        if (a > func_0016E450(o) / 2.0f) {
            func_001DC4E0(o, 0);
            *(u8*)(self + 0x70) = 1;
        }
    }
    if (*(u8*)(self + 0x70) == 1 && func_00182E50(o) && func_001DB6B0(o, self)) return;
    if (func_0016E260(o)) {
        V12 t; func_000DCC90(&t, D_00871420); func_00163F10(self, &t, 0.0f); func_000D2760(&t, -1);
    } else {
        func_00176D90(self);
    }
}
