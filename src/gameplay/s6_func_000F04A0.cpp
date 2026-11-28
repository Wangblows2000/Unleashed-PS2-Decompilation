#include "common.h"
extern "C" int func_000EBA80(void*);
extern "C" void func_00110CF0(void*, int);
extern "C" void func_00110D50(void*, int, int);
extern "C" int func_000F0540(void*);
extern char D_0087F7B0[];
struct S { char pad[0x18]; void* f18; char pad2[0x40]; int f5C; };
extern "C" u8 func_000F04A0(S* s, int a) {
    if (func_000EBA80(D_0087F7B0)) {
        func_00110CF0(s->f18, a);
        return 1;
    }
    if (s->f5C == 0) {
        func_00110D50(s->f18, a, 1);
        s->f5C++;
        return 0;
    }
    return (u8)(!func_000F0540(s->f18)) & 0xFF;
}
