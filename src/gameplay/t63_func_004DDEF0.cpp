#include "common.h"
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" int func_000FE040(void* p, const char* name);
extern "C" void func_0039C9E0(void* p, int idx, int a, int b, f32 t);
extern "C" void func_0039C070(void* p, f32 t);
extern "C" char D_00805B88[];
struct S { char pad[0x24]; u8 f24; char p1[0x30 - 0x25]; char sub[0x60 - 0x30]; void* f60; };
extern "C" void func_004DDEF0(S* s, int mode, f32 t) {
    switch (mode) {
    case 0:
        if (s->f60 != 0) {
            char buf[0x40];
            func_00681230(buf, D_00805B88);
            int idx = func_000FE040(s->sub, buf);
            if (idx >= 0) {
                func_0039C9E0(s->f60, idx, 0, 0, 0.2f);
                func_0039C070(s->f60, t);
                s->f24 = 1;
            }
        }
        break;
    case 1:
        s->f24 = 0;
        break;
    }
}
