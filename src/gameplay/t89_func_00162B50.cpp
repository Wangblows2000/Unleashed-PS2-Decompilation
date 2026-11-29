#include "common.h"
extern "C" void func_000F98C0(void*, const void*);
extern "C" void func_000D2760(void*, s32);
struct S {
    char b[0xC];
    S(const S& o) { func_000F98C0(this, &o); }
    ~S() { func_000D2760(this, -1); }
};
class UnkVirt_00162B50 {
public:
    long use;
    long weak;
    virtual ~UnkVirt_00162B50();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_00162B50* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
extern "C" SP func_00163D40(void*, S);
extern "C" void func_00162CA0(void*, void*, SP, void*, f32);
extern "C" s32 func_00162B50(void* a, void* b, S s, void* d, f32 f) {
    SP sp = func_00163D40(b, s);
    func_00162CA0(a, b, sp, d, f);
    return 0;
}
