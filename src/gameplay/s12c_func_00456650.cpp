#include "common.h"
struct S12c456650 { int pad0; char* o; };
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_000FD460(void*, int, int, int, int);
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
extern "C" void func_00451B50(void*);
extern "C" void func_00454EC0(char*);
extern "C" void func_00345A40(int, char*);
extern "C" void func_000FD190(void*);
extern "C" void func_00505020(int, int);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_002C4C60(int, int, int);
extern "C" void func_002C0BE0(int, int, int);
extern "C" int func_004CA980();
extern "C" void func_00453DA0(char*);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" u8 D_00873718;
extern "C" u8 D_008721EC;
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" char D_00874A00[];
extern "C" char D_00897CA0[];


static inline bool DoneO(S12c456650* s, int off) {
    if (func_000FD610(s->o + off) && func_000FD720(s->o + off)) return true;
    return false;
}

static inline char* Get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00897CA0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}

#define YIELD(n) do { resumed = 0; *st = n; case n: if (!(s8)resumed) return 1; } while (0)

extern "C" int func_00456650(S12c456650* self) {
    char* o = self->o;
    u16* st = (u16*)(o + 0x188);
    int resumed = 1;
    switch (*st) {
    case 0:
        func_0067ECC8(o + 0x16C, 0, 0x18);
        func_000FD460(self->o + 0x30, 0x1270, 0xB, 0, 0);
        while (!DoneO(self, 0x30)) YIELD(0xA5C);
        func_00451B50(self);
        func_00454EC0(self->o);
        func_000FD460(self->o + 0x88, 0x22, 0xB, 0, 0);
        while (!DoneO(self, 0x88)) YIELD(0xA74);
        func_00345A40(*(int*)(self->o + 0x164), self->o + 0x88);
        if (D_00873718) func_000FD190(self->o + 0x88);
        func_000FD460(self->o + 0xE0, 0x1273, 0xB, 0, 0);
        while (!DoneO(self, 0xE0)) YIELD(0xA89);
        func_00505020(*(int*)(Get() + 0xC), 3);
        {
            int v = *(int*)(func_000FDA10(self->o + 0xE0, 0) + 0x14);
            func_002C4C60(*(int*)(Get() + 4), 1, v);
        }
        if (D_008721EC) func_000FD190(self->o + 0xE0);
        func_002C0BE0(*(int*)(Get() + 8), 0x45, 0);
        for (;;) {
            if (!func_004CA980()) func_00453DA0(self->o);
            YIELD(0xA96);
        }
    }
    *st = 0;
    return 3;
}
