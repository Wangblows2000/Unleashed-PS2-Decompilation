#include "common.h"
struct Ob { char pad[0x28]; s32 f28; };
struct Hd { char pad[4]; Ob* f4; char pad2[0xC]; void* f14; };
extern "C" char D_0087C1E0[];
extern "C" void Matrix4_Multiply(char*, const char*, ...);
extern "C" s32 func_005169E0(Ob*, char*);
extern "C" void func_0051E430(void*, s32, s32);
extern "C" void func_005325B0(void*, Ob*, char*, s32);
extern "C" void func_00532F30(Ob*, char*, void*, s32, u32);
extern "C" void func_00532A40(Ob*, char*, void*, s32, u32);
static inline bool miss(Ob* o, char* b) { bool r = func_005169E0(o, b) ^ 1; return r; }
extern "C" void func_000D9580(s32 id, Hd* h, s32 a, u32 flags) {
    char buf[64];
    Matrix4_Multiply(buf, D_0087C1E0, id);
    if (miss(h->f4, buf)) {
        func_0051E430(h->f14, h->f4->f28, 0);
        func_005325B0(h->f14, h->f4, buf, 1);
        void* w = h->f14;
        Ob* o = h->f4;
        if (flags & ~2) {
            func_00532F30(o, buf, w, a, flags);
        } else {
            func_00532A40(o, buf, w, a, flags);
        }
    }
}
