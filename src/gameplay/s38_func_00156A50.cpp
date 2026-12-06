#include "common.h"
extern "C" void* func_0013EAD0(u32 n);
extern "C" void SQCollectable_Construct(void* p);
extern "C" void func_00118DF0(void* p);
extern "C" void func_00118E10(void* p);
extern "C" void func_001179D0(void* a, void* b, void* c);
extern "C" void func_001162C0(void* p, int f);
extern "C" void func_00149E70(void* a, void* b);
struct Sb { char x[0x0]; };
struct N38 { u32 vt; char pad[0x8]; u32 c; u32 d; void* owner; char sub[0xC]; };
extern "C" u8 D_0084B190[];
extern "C" N38* func_00156A50(u8* owner, void* arg) {
    N38* o = (N38*)func_0013EAD0(0x24);
    if (o) {
        SQCollectable_Construct(o);
        *(void**)o = D_0084B190;
        func_00118DF0(&o->sub);
        char tmp[8];
        func_00118E10(tmp);
        func_001179D0(&o->sub, arg, tmp);
        func_001162C0(tmp, -1);
        o->c = 0;
        o->d = 0;
        o->owner = owner;
        func_00149E70(owner + 0x3C, o);
    }
    return o;
}
