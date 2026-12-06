#include "common.h"
extern "C" char D_007CB2D0[];
extern "C" void* func_0028DEF0(u32 n, const char* file, s32 line);
extern "C" void func_00288FD0(void* p);
extern "C" void func_002865A0(void* h, void* p);
extern "C" void func_00286560(void* h, s32 f);
extern "C" void CsdmRCPtr_Assign(void* h, const void* o);
extern "C" void func_00280B50();
struct FP { void (*f)(); FP(void (*p)()) : f(p) {} };
struct Fn { FP f; Fn(FP x) : f(x) {} };
extern "C" void func_002863F0(void* p, const Fn& fn);
class CO_00286410_00286430 {
public:
    virtual void v0();
    CO_00286410_00286430();
    ~CO_00286410_00286430();
};
class C_0084A130 : public CO_00286410_00286430 {
public:
    void* ptr;
    C_0084A130(void* p) { func_002865A0(this, p); }
    virtual ~C_0084A130() {}
};
class C_00851EA0 : public CO_00286410_00286430 {
public:
    void* ptr;
    C_00851EA0(void* p) { func_002865A0(this, p); }
    virtual ~C_00851EA0() {}
};
class C_00851EB0 {
public:
    virtual ~C_00851EB0();
    C_0084A130 m4;
    void* fC;
    void Reset() {
        func_00286560(&m4, 0);
        fC = 0;
    }
    C_00851EB0() : m4(0) { Reset(); }
};
class C_00851EF0 : public C_00851EB0 {
public:
    char pad10[4];
    f32 f14;
    C_00851EA0 m18;
    C_00851EF0(f32 k);
    virtual ~C_00851EF0();
};
C_00851EF0::C_00851EF0(f32 k) : f14(k), m18(0) {
    void* p = func_0028DEF0(0x144, D_007CB2D0, 0x36);
    func_00288FD0(p);
    FP f(func_00280B50);
    C_0084A130 h(p);
    if (h.ptr) func_002863F0(h.ptr, Fn(f));
    Reset();
    CsdmRCPtr_Assign(&m4, &h);
    fC = p;
}
