#include "common.h"
extern "C" char D_00877120[];
extern "C" char D_00898430[];
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" s32 D_008738C0;
extern "C" void func_000E4C90(void* p);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" s32 func_000E5540(void* p, int a);
extern "C" int func_000FD610(void* p);
extern "C" void func_000FD190(void* p);
extern "C" void func_000D6500(int a);
extern "C" void func_004AFD90(void* p, int a);
extern "C" void* func_000D6BD0(int n);
extern "C" void* func_0033F5D0(void* p, void* a, int b);
extern "C" void func_00343A90(void* p, int a);
extern "C" void func_00345A40(void* p, void* a);
extern "C" void func_004AFC70(void* p);
extern "C" void func_004B00A0(void* p);
static inline char* inst() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            func_000E4C90(D_00877120);
            func_00539F80(D_00877120, func_000E4CE0, D_00898430);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" void func_004AFEC0(char* self) {
    s16 st = *(s16*)(self + 0x67C);
    if (st == 0) {
    } else if (st == 1) {
        D_008738C0 = D_008738C0 + 1;
        if (!(D_008738C0 < 6)) {
            D_008738C0 = 0;
            if (func_000FD610(self + 0x258)) {
                func_000FD190(self + 0x258);
                func_000D6500(8);
            }
            (*(s16*)(self + 0x67C))++;
        }
    } else if (st == 2) {
        *(u8*)(self + 0x615) = 0;
        if (*(u8*)(self + 0x60C) == 0) func_004AFD90(self, -1);
        else func_004AFD90(self, *(s16*)(self + 0x688));
        (*(s16*)(self + 0x67C))++;
    } else if (st == 3) {
        if ((u8)func_000FD610(self + 0x258)) {
            if (*(void**)(self + 0x284) == 0) {
                void* p;
                if ((p = func_000D6BD0(0xD0)) != 0) {
                    p = func_0033F5D0(p, self + 0x258, func_000E5540(inst(), 0x11));
                }
                *(void**)(self + 0x284) = p;
            } else {
                *(u8*)(self + 0x615) = 0;
                func_00343A90(*(void**)(self + 0x284), 0);
                func_00345A40(*(void**)(self + 0x284), self + 0x258);
            }
            (*(s16*)(self + 0x67C))++;
        }
    } else if (st == 4) {
        if (*(u8*)(self + 0x60C)) func_004AFC70(self);
        func_004B00A0(self);
        *(s16*)(self + 0x67C) = 0;
        *(u8*)(self + 0x615) = 1;
    }
}
