#include "common.h"
extern "C" {
extern char D_0087F7B0[];
extern char D_007A6CD8[];
extern char D_007A7090[];
void func_000E5AD0();
void func_000D8FB0(void*);
void* func_000E77B0();
void func_001EC880(void*);
void func_001EDAE0(void*, void*);
s32 func_0010D330(void*);
s32 func_0010D470(void*);
s32 func_0010D300(void*);
s32 func_000E7490(void*);
s32 func_000E7D50(void*);
void func_000D61D0(s32);
void* func_000DECC0();
void func_0029DFE0(void*, char*);
void func_000D9180(void*);
void* func_000E59B0();
void DisplayerListArray_Create(void*);
s32 func_000FC820();
void* func_000E5920();
void func_000E5300(void*);
void func_000E52F0(void*, s32);
void func_001ECE10(void*, s32, char*);
void func_001F76C0();
void* func_001F7740();
void func_001F7980(void*);
void CEnemiesNutsPool_Create();
void* func_000E5540(void*, s32);
void func_00440CD0(void*);
s32 CCameraChanger_Create(s32);
void func_001EEA70(void*);
void* func_000E5A40();
void func_000E1BB0(void*, s32);
}
struct O { char pad0[4]; s32 f4; char pad8[0x1C - 8]; s32 f1C; char pad20[0x6EC - 0x20]; char m6EC[0x6F8 - 0x6EC]; s32 f6F8; };
extern "C" void MActionSonic_vfunc00(O* self) {
    func_000E5AD0();
    func_000D8FB0(self);
    func_001EC880(func_000E77B0());
    func_001EDAE0(func_000E77B0(), self->m6EC);
    if (func_0010D330(D_0087F7B0)) {
        func_000D61D0(5);
    } else if (func_0010D470(D_0087F7B0)) {
        if (func_000E7490(D_0087F7B0) == 0x2E) func_000D61D0(10);
        else func_000D61D0(1);
    } else if (func_0010D300(D_0087F7B0) && !func_0010D470(D_0087F7B0)) {
        if (func_000E7490(D_0087F7B0) == 0x58) func_000D61D0(11);
        else if (func_000E7490(D_0087F7B0) == 10 || func_000E7490(D_0087F7B0) == 0x16 || func_000E7490(D_0087F7B0) == 0x28) func_000D61D0(3);
        else func_000D61D0(4);
    } else {
        if (!func_000E7D50(D_0087F7B0)) {
            if (func_000E7490(D_0087F7B0) == 0x2A) func_000D61D0(9);
            else func_000D61D0(1);
        } else func_000D61D0(2);
    }
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(self);
    self->f1C = 0;
    DisplayerListArray_Create(func_000E59B0());
    self->f4 = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    func_001ECE10(func_000E77B0(), 0x32000, D_007A7090);
    func_001F76C0();
    func_001F7980(func_001F7740());
    CEnemiesNutsPool_Create();
    func_00440CD0(func_000E5540(func_000E5920(), 0xD));
    self->f6F8 = CCameraChanger_Create(0);
    func_001EEA70(func_000E77B0());
    func_000E1BB0(func_000E5A40(), 0);
}
/* MActionSonic_vfunc00 was func_000E7AA0 (address 0x000E7AA0); evidence: analysis/naming/names.csv */
