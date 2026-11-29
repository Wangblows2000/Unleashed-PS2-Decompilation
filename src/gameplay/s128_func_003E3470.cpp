#include "common.h"
extern "C" char D_007F4C28[];
extern "C" char D_007F4C38[];
extern "C" char D_007F4C48[];
extern "C" char D_007F4C58[];
extern "C" char D_007F4C68[];
extern "C" int func_00216E60(void* p);
extern "C" int func_002173B0(void* p, void* s);
extern "C" void func_002178B0(void* p, void* s);
extern "C" void func_00343AC0(int p, float f);
static inline bool chk(char* self) {
    bool r;
    if (!func_00216E60(self + 0x4FC)) r = 1;
    else if (!func_002173B0(self + 0x4FC, D_007F4C28)) r = 0;
    else if (!func_002173B0(self + 0x4FC, D_007F4C48)) r = 0;
    else if (!func_002173B0(self + 0x4FC, D_007F4C38)) r = 0;
    else if (!func_002173B0(self + 0x4FC, D_007F4C58)) r = 0;
    else if (!func_002173B0(self + 0x4FC, D_007F4C68)) r = 0;
    else r = 1;
    return r;
}
extern "C" void func_003E3470(char* self) {
    if (chk(self)) {
        func_002178B0(self + 0x4FC, D_007F4C28);
        func_002178B0(self + 0x4FC, D_007F4C38);
        func_002178B0(self + 0x4FC, D_007F4C48);
        func_002178B0(self + 0x4FC, D_007F4C58);
        func_002178B0(self + 0x4FC, D_007F4C68);
        func_00343AC0(*(int*)(self + 0x2DC), 1.0f);
        *(int*)(self + 0x924) = 2;
    }
}
