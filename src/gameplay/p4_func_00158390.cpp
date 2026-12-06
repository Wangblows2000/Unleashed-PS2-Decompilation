#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_0011C850(s32 n);
extern "C" void func_0067ECC8(void* p, s32 c, s32 n);
extern "C" s32 func_00119AD0(void* v);
extern "C" s32 sq_getinteger(void* v, s32 idx, s32* out);
extern "C" s32 sq_throwerror(void* v, const char* s);
extern "C" s32 sq_setinstanceup(void* v, s32 idx, void* p);
extern "C" void sq_setreleasehook(void* v, s32 idx, s32 (*hook)(void*, s32));
extern "C" s32 func_001582F0(void*, s32);
extern "C" char D_007AC960[];
class C_0084B240 {
public:
    C_0084B240() {}
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ~C_0084B240();
};
class C_0084B270 : public C_0084B240 {
public:
    s32 size;
    s32 alloc;
    s32 pos;
    void* buf;
    u8 owns;
    C_0084B270(s32 n) {
        size = n;
        alloc = n;
        buf = func_0011C850(n);
        func_0067ECC8(buf, 0, size);
        pos = 0;
        owns = 1;
    }
    virtual void v0();
    virtual ~C_0084B270();
};
extern "C" s32 SQBlob_SqCtor(void* v) {
    s32 n;
    s32 top = func_00119AD0(v);
    n = 0;
    if (top == 2) {
        sq_getinteger(v, 2, &n);
    }
    if (n < 0) {
        return sq_throwerror(v, D_007AC960);
    }
    C_0084B270* b = new C_0084B270(n);
    if (sq_setinstanceup(v, 1, b) < 0) {
        delete b;
        return sq_throwerror(v, D_007AC960);
    }
    sq_setreleasehook(v, 1, func_001582F0);
    return 0;
}
/* SQBlob_SqCtor was func_00158390 (address 0x00158390); evidence: analysis/naming/names.csv */
