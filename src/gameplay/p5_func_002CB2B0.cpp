#include "common.h"
struct P8 { int a, b; };
struct Sm;
struct TW_002CB2B0 {
};
extern "C" void* D_00872F70;
extern "C" char D_007CE6C0[];
extern "C" void SquirrelObject_Construct(Sm* s);
extern "C" void SquirrelObject_Destruct(Sm* s, int f);
extern "C" void SquirrelObject_OperatorAssign(Sm* s, const Sm& o);
extern "C" Sm* func_001F5C00(void);
extern "C" Sm func_001F5340(Sm* s, char* name);
extern "C" void sq_pushobject(void* v, P8 o);
extern "C" void sq_call(void* v, int n, int r, int e);
extern "C" void func_001F46B0(TW_002CB2B0 t, void* v, int idx);
struct Sm {
    char b[12];
    Sm() { SquirrelObject_Construct(this); }
    ~Sm() { SquirrelObject_Destruct(this, -1); }
    P8 h() { return *(P8*)(b + 4); }
};
struct SF_002CB2B0 {
    void* v;
    Sm object;
    Sm func;
    SF_002CB2B0(char* name) {
        v = D_00872F70;
        SquirrelObject_OperatorAssign(&object, *func_001F5C00());
        SquirrelObject_OperatorAssign(&func, func_001F5340(&object, name));
    }
    void operator()() {
        sq_pushobject(v, func.h());
        sq_pushobject(v, object.h());
        sq_call(v, 1, 1, 1);
        func_001F46B0(TW_002CB2B0(), v, -1);
    }
};
extern "C" void func_002CB2B0(u8* self) {
    if (*(u16*)(*(u8**)*(u8**)(self + 0x20) + 4) & 4) return;
    SF_002CB2B0 sf(D_007CE6C0);
    sf();
}
