#include "common.h"
extern "C" char D_00877120[];
extern "C" char D_00897F90[];
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" u8 D_0085A4C0[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" s32 func_000E5540(void* p, int a);
extern "C" void TObject_Construct(void* p, int a);
extern "C" void func_000E2BC0(void* p);
extern "C" void func_00222DC0(void* p);
extern "C" void func_000D2930(void* p);
extern "C" void func_0043A3E0(void* p);
extern "C" void func_00216C70(void* p);
extern "C" void func_00406110(void* p);
extern "C" void func_00406EC0(void* p);
extern "C" void func_0042C060(void* p);
extern "C" void func_0043C630(void* p);
extern "C" void func_00477720(void* p);
extern "C" void func_00478850(void* p, int a);
extern "C" void __construct_array(void* p, void (*a)(), void (*b)(), int c, int d);
extern "C" void func_00237260();
extern "C" void func_000D2760();
extern "C" void func_000EBD60();
extern "C" void func_000DB3D0();
static inline void clr3(char* b) { int* q = (int*)b; u32 i = 0; do { q[i] = 0; i++; } while (i < 3); }
extern "C" char* func_00478610(char* self) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, func_000E4CE0, D_00897F90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 0x11));
    *(void**)(self + 0x1C) = D_0085A4C0;
    func_000E2BC0(self + 0x20);
    func_00222DC0(self + 0x144);
    func_000D2930(self + 0x154);
    func_0043A3E0(self + 0x1B0);
    func_00216C70(self + 0x1D0);
    clr3(self + 0x1E8);
    func_00216C70(self + 0x1F4);
    clr3(self + 0x20C);
    func_00406110(self + 0x220);
    func_00406EC0(self + 0x400);
    clr3(self + 0x428);
    __construct_array(self + 0x444, func_00237260, func_000D2760, 0xC, 3);
    __construct_array(self + 0x470, func_000EBD60, func_000DB3D0, 0x10, 3);
    func_0042C060(self + 0x4A0);
    func_0043C630(self + 0x4C0);
    func_00477720(self + 0x514);
    func_00216C70(self + 0x5C8);
    clr3(self + 0x5E0);
    func_00216C70(self + 0x5EC);
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, func_000E4CE0, D_00897F90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_00478850(self, func_000E5540(D_00872CD8, 0x11));
    return self;
}
