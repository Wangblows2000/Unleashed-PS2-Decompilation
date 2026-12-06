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
class CSDLIB_RCPtr_unsigned_char : public CO_00286410_00286430 {
public:
    void* ptr;
    CSDLIB_RCPtr_unsigned_char(void* p) { func_002865A0(this, p); }
    virtual ~CSDLIB_RCPtr_unsigned_char() {}
};
class CSDLIB_RCPtr_CSDLIB_MATRIX1 : public CO_00286410_00286430 {
public:
    void* ptr;
    CSDLIB_RCPtr_CSDLIB_MATRIX1(void* p) { func_002865A0(this, p); }
    virtual ~CSDLIB_RCPtr_CSDLIB_MATRIX1() {}
};
class CSDLIB_CResourceBase_CSDLIB_MotionPattern {
public:
    virtual ~CSDLIB_CResourceBase_CSDLIB_MotionPattern();
    CSDLIB_RCPtr_unsigned_char m4;
    void* fC;
    void Reset() {
        func_00286560(&m4, 0);
        fC = 0;
    }
    CSDLIB_CResourceBase_CSDLIB_MotionPattern() : m4(0) { Reset(); }
};
class CSDLIB_CMotionPattern : public CSDLIB_CResourceBase_CSDLIB_MotionPattern {
public:
    char pad10[4];
    f32 f14;
    CSDLIB_RCPtr_CSDLIB_MATRIX1 m18;
    CSDLIB_CMotionPattern(f32 k);
    virtual ~CSDLIB_CMotionPattern();
};
CSDLIB_CMotionPattern::CSDLIB_CMotionPattern(f32 k) : f14(k), m18(0) {
    void* p = func_0028DEF0(0x144, D_007CB2D0, 0x36);
    func_00288FD0(p);
    FP f(func_00280B50);
    CSDLIB_RCPtr_unsigned_char h(p);
    if (h.ptr) func_002863F0(h.ptr, Fn(f));
    Reset();
    CsdmRCPtr_Assign(&m4, &h);
    fC = p;
}
