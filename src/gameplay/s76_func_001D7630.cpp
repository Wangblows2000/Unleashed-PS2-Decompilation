#include "common.h"
extern "C" int func_00182E50(void*);
extern "C" int func_00184920(void*);
extern "C" int func_001DD5C0(void*);
extern "C" int func_001DCE10(void*);
extern "C" int func_001D77B0(void*, int);
extern "C" void func_001847F0(void*, void*);
extern "C" int func_00238FD0(void*);
extern "C" int func_001D8910(void*);
extern "C" int func_001E3950(void*);
extern "C" void* func_001D8920(void*);
extern "C" int func_001D7840(void*, int);
extern "C" int func_00183850(void*);
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void v1(); virtual void v2(); };
class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual int v14(); };
struct SP {
    void* p; Cnt* c;
    ~SP() {
        Cnt* q = c;
        if (q) {
            if (--q->use == 0) {
                q->v1();
                if (--q->weak == 0) q->v2();
            }
        }
    }
};
extern "C" int func_001D7630(char* s) {
    if (func_00182E50(s)) {
        if (func_00184920(s)) {
            if (func_001DD5C0(s)) {
                return func_001D77B0(s, func_001DCE10(s));
            }
            SP p;
            func_001847F0(&p, s);
            return func_001D77B0(s, func_00238FD0(p.p));
        }
        if (func_001DD5C0(s)) {
            return func_001D77B0(s, func_001DCE10(s));
        }
        if (func_001D8910(s)) {
            if (func_001E3950(s)) {
                Obj* o = (Obj*)func_001D8920(s);
                return func_001D77B0(s, o->v14());
            }
        }
        return func_001D7840(s, *(int*)(s + 0x280));
    }
    return func_00183850(s);
}
