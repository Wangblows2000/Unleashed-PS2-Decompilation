#include "common.h"
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC& operator=(const SC& r) {
        CB* tmp = r.pi;
        if (tmp != pi) {
            if (tmp != 0) tmp->add_ref();
            if (pi != 0) pi->release();
            pi = tmp;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; };
struct T {
    s32 w0;
    SP sp;
    s32 wC;
    s32 w10;
    s32 w14;
    T& operator=(const T& o) { sp = o.sp; w14 = o.w14; return *this; }
};
extern "C" char D_007D0308[];
extern "C" void func_00224C80();
extern "C" s32 func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, char*, s32);
extern "C" s32 func_0011A5C0(void*, s32);
extern "C" void func_00119AE0(void*, s32);
extern "C" void func_00119B80(void*, s32);
extern "C" s32 func_0011AD00(void*, s32, s32, s32);
extern "C" void func_001199F0(void*, s32, T***, void*);
extern "C" void func_002E69B0(void* L, T** src) {
    s32 top = func_00119AD0(L);
    func_00118F20(L);
    func_00116C00(L, D_007D0308, -1);
    s32 ok;
    if (func_0011A5C0(L, -2) < 0) {
        func_00119AE0(L, top);
        ok = 0;
    } else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) {
            func_00119AE0(L, top);
            ok = 0;
        } else {
            func_00119B80(L, -2);
            ok = 1;
        }
    }
    if (!ok) return;
    T** ud = 0;
    func_001199F0(L, -1, &ud, (void*)func_00224C80);
    if (ud) **ud = **src;
}
