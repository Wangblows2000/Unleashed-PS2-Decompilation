#include "common.h"
struct S12El { s32 a; char* name; char pad[0xC]; };
struct S12Arr { u32 n; S12El* p; };
struct S12In { char pad[4]; char* tab; };
struct S12Self { char pad[0xC]; S12In* in; };
struct S12R { char pad[0x14]; void* o; };
extern "C" char D_007A6968[];
extern "C" char D_007A6970[];
extern "C" void func_000DA1A0(S12Self* s, u32 n);
extern "C" int func_00681230(char* d, const char* f, ...);
extern "C" s32 func_00681AF0(const char* s);
extern "C" s32 func_000FE040(void* o, const char* s);
extern "C" S12R* func_000FDA10(void* o, s32 i);
extern "C" void func_00504520(void* o, char* t, S12El* e, s32 a, s32 b, s32 c, s32 d);
extern "C" void func_000DAC00(S12Self* s);
extern "C" s32 func_000DA580(S12Self* self, s32 unused, S12Arr* arr, void* o, const char* sfx) {
    u32 n = arr->n;
    if (n != 0) {
        func_000DA1A0(self, n);
        u32 i;
        S12El* e = arr->p;
        for (i = 0; i < n; i++, e++) {
            char buf[0x88];
            char tmp[8];
            func_00681230(buf, D_007A6968, e->name);
            char* q = buf + (func_00681AF0(buf) - 4);
            func_00681230(tmp, D_007A6968, q);
            func_00681230(q, D_007A6970, sfx, tmp);
            s32 r = func_000FE040(o, buf);
            if (r < 0) {
                r = func_000FE040(o, e->name);
            }
            func_00504520(func_000FDA10(o, r)->o, self->in->tab + i * 0x50, e, 0, 1, 1, 0);
        }
        func_000DAC00(self);
    }
    return 1;
}
