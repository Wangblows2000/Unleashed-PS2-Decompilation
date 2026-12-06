#include "common.h"
struct Ob { char pad[0x28]; s32 f28; };
struct Hd { char pad[4]; Ob* f4; char pad2[8]; void* f10; void* f14; };
extern "C" char D_0087C1E0[];
extern "C" char D_0087C190[];
extern "C" void Matrix4_Multiply(char*, const char*, ...);
extern "C" s32 func_005169E0(Ob*, char*);
extern "C" void func_0051E430(void*, s32, s32);
extern "C" void func_00518E40(void*, void*, Ob*, char*, const char*, s32);
extern "C" void func_005316A0(void*, void*, void*, s32, s32);
static inline bool miss(Ob* o, char* b) { bool r = func_005169E0(o, b) ^ 1; return r; }
extern "C" void func_000D9650(s32 id, Hd* h, void** p, s32 a, s32 b) {
    char buf[64];
    const char* nm = D_0087C190;
    Matrix4_Multiply(buf, D_0087C1E0, id);
    if (miss(h->f4, buf)) {
        func_0051E430(h->f14, h->f4->f28, 0);
        func_00518E40(h->f10, h->f14, h->f4, buf, nm, 1);
        func_005316A0(*p, h->f10, h->f14, a, b);
    }
}
