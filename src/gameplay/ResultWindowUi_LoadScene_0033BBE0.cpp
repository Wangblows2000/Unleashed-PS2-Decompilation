#include "common.h"
struct M32 { char b[0x20]; };
struct O32 { char pad[0x150]; M32 k; char pad2[0x1BC - 0x170]; M32 m; };
extern u8 D_007D53B0[];
extern u8 D_007D53D0[];
extern s32 D_0087F7C4[];
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" void* func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, void*);
extern "C" s32 func_00216E60(void*);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void ResultWindowUi_LoadScene(O32* self) {
    LoadNcpFilesFromArchive(&self->k);
    if (D_0087F7C4[0] == 0) {
        func_00216E00(&self->m, func_00222FE0(&self->k, D_007D53B0));
    } else {
        func_00216E00(&self->m, func_00222FE0(&self->k, D_007D53D0));
    }
    if (func_00216E60(&self->m)) {
        func_00216F00(&self->m);
        func_00217140(&self->m);
        func_00217220(&self->m);
    }
}
/* ResultWindowUi_LoadScene was func_0033BBE0 (address 0x0033BBE0); evidence: analysis/naming/names.csv */
