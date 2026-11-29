#include "common.h"
extern "C" u32 D_0082E8F8[];
extern "C" u32 D_0082E910[];
extern "C" u32 D_0082E928[];
extern "C" u32 D_0082E940[];
extern "C" u32 D_0082E958[];
extern "C" char D_0082E990[];
extern "C" char D_0082E998[];
extern "C" void func_0068E490(void* a, u32 b, char* c, s32 e);
extern "C" s32 func_0068E520(void* a, u32 b, char* c, char* d, s32 e);
extern "C" void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
struct S68F730 { char pad[0x20]; u8 st[4]; char pad2[0x3C]; void* p60; };
extern "C" void func_0068F730(S68F730* self) {
    s32 sum = 0;
    switch (self->st[1]) {
    case 0:
        func_0068E490(self->p60, D_0082E8F8[0], D_0082E990, 1);
        func_0068E490(self->p60, D_0082E910[0], D_0082E990, 1);
        func_0068E490(self->p60, D_0082E928[0], D_0082E990, 1);
        func_0068E490(self->p60, D_0082E940[0], D_0082E990, 1);
        func_0068E490(self->p60, D_0082E958[0], D_0082E990, 1);
        func_002C5C30(0xB04A9, 0, 0, 0);
        for (s32 i = 1; i < 4; i++) self->st[i] = 0;
        self->st[1] = 1;
        break;
    case 1:
        sum += func_0068E520(self->p60, D_0082E8F8[0], D_0082E990, D_0082E998, 3);
        sum += func_0068E520(self->p60, D_0082E910[0], D_0082E990, D_0082E998, 3);
        sum += func_0068E520(self->p60, D_0082E928[0], D_0082E990, D_0082E998, 3);
        sum += func_0068E520(self->p60, D_0082E940[0], D_0082E990, D_0082E998, 1);
        sum += func_0068E520(self->p60, D_0082E958[0], D_0082E990, D_0082E998, 1);
        if (sum == 0) {
            for (s32 i = 0; i < 4; i++) self->st[i] = 0;
            self->st[0] = 2;
        }
        break;
    }
}
