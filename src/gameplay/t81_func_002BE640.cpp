#include "common.h"
extern "C" {
void HeapStack_Push(s32 n);
void HeapStack_Pop();
void* func_000D6BD0(u32 n);
void func_000D6BF0(void* p);
}
class C_0084A630 {
public:
    s32 f0; char p4[8];
    C_0084A630() : f0(0) {}
    virtual ~C_0084A630();
};
class C_0084A600 : public C_0084A630 { public: C_0084A600() {} virtual ~C_0084A600(); };
class C_00852C08 : public C_0084A600 { public: s32 f10; C_00852C08() : f10(0) {} virtual ~C_00852C08(); };
typedef C_00852C08 T;
class C_0084A720 {
public:
    long use; long weak;
    C_0084A720() : use(1), weak(1) {}
    virtual ~C_0084A720();
    virtual void dispose() = 0;
};
class C_00852BF0 : public C_0084A720 { public: T* p; C_00852BF0(T* x) : p(x) {} virtual ~C_00852BF0(); virtual void dispose(); };
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6B0& e);
struct SP { T* px; C_0084A720* pn; };
extern "C" void func_000E9D30(C_0084A720** pn, T* a, T* b);
extern "C" void func_002BE640(SP* sp) {
    HeapStack_Push(2);
    T* p = new T;
    HeapStack_Pop();
    sp->px = p;
    sp->pn = 0;
    sp->pn = new C_00852BF0(p);
    if (sp->pn == 0) {
        delete p;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&sp->pn, p, p);
}
