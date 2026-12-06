#include "common.h"
struct H { void* vt; void* p; };
struct Z { u8 c; };
struct Inner { char pad[0x44]; char* name44; char pad48[0x1C]; char* name64; };
struct Ref { char pad[0xC]; Inner* p; };
struct Obj {
    char pad0[0xC];
    Inner* pC;
    char pad10[0x24];
    Ref* p34;
    Ref* p38;
    char pad3C[4];
    Ref* p40;
    char pad44[8];
    H h4C;
};
extern "C" {
extern const char D_007CB330[];
s32 func_00681890(const char*, const char*);
s32 func_00681AF0(const char*);
char* func_0028DEF0(int, const char*, int);
void func_006819D8(char*, const char*);
void func_002865A0(void*, void*);
void func_002863D0(void*, s8);
char* func_002864C0(void*);
void func_0028E420(Inner*, Inner*, Inner*, Inner*);
void func_0028ED40(Inner*);
}
static inline void seta(H* h, void* p, Z z) {
    func_002865A0(h, p);
    if (h->p) func_002863D0(h->p, (s8)z.c);
}
extern "C" void func_00282910(Obj* o, const char* str) {
    Inner* in = o->p34->p;
    if (in->name64) {
        if (!func_00681890(str, in->name64)) return;
    } else {
        if (!func_00681890(str, o->pC->name44)) return;
    }
    char* buf = func_0028DEF0(func_00681AF0(str) + 1, D_007CB330, 0x80D);
    func_006819D8(buf, str);
    seta(&o->h4C, buf, Z());
    in->name64 = func_002864C0(&o->h4C);
    if (o->p38) func_0028E420(in, o->pC, o->p40->p, o->p38->p);
    func_0028ED40(in);
}
