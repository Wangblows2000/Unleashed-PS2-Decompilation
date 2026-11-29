#include "common.h"
extern "C" void func_000DCC90(void* s, const char* c);
extern "C" void func_000D2760(void* s, int f);
struct Str {
    char b[0xC];
    Str(const char* c) { func_000DCC90(this, c); }
    ~Str() { func_000D2760(this, -1); }
};
class UnkVirt_00209CE0 { public: virtual void v0(); virtual char** v1(); };
struct Node { char pad[0x18]; UnkVirt_00209CE0* val; };
struct It { Node* p; It(const It& o); };
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SP {
    void* px;
    CB* pn;
    SP(const SP& o);
    ~SP() { if (pn) pn->release(); }
};
extern "C" void* func_00164070();
extern "C" void func_0020AB00(char* s);
extern "C" It func_00176AD0(void* m, const Str& k);
extern "C" int func_00681890(const char* a, const char* b);
extern "C" u32 func_00176A80(UnkVirt_00209CE0** v);
extern "C" void func_0016E2C0(void* o, int n);
extern "C" SP func_00163F10(char* s, const Str& k, f32 t);
extern "C" char* D_007A6000[];
extern "C" char* D_007AE870[];
extern "C" char* D_008712C4;
extern "C" char D_007C48A8[];
extern "C" void func_00209CE0(char* s) {
    void* o = func_00164070();
    func_0020AB00(s);
    u8 found = 0;
    {
        Str key(D_007C48A8);
        It it = func_00176AD0(s + 0x38, key);
        if (it.p != (Node*)(s + 0x3C)) {
            UnkVirt_00209CE0* x = it.p->val;
            char** n = x ? x->v1() : D_007A6000;
            if (func_00681890(*n, D_007AE870[0]) == 0) found = func_00176A80(&it.p->val);
        }
    }
    if (found) {
        func_0016E2C0(o, 0x3C);
    } else {
        Str k2(D_008712C4);
        func_00163F10(s, k2, 0.0f);
    }
}
