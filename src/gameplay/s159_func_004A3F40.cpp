#include "common.h"
extern char D_00801E80[];
extern char D_00801E90[];
extern "C" void* func_003FBD70();
extern "C" int func_003FC1F0(void*, u16);
extern "C" int func_003FC200(void*, u16);
extern "C" int func_003FC140(void*);
extern "C" f32 func_003FC150(void*, u16);
extern "C" f32 func_003FC170(void*, u16);
extern "C" void* func_000D6BE0(int);
extern "C" void* func_000D6BD0(int);
extern "C" int func_000FD610(void*);
extern "C" char* func_0033F5D0(char*, void*, int);
extern "C" void LoadNcpFilesFromArchive(void*, void*);
extern "C" void* func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, void*);
extern "C" void func_002185F0(void*, void*, f32);
extern "C" void func_00217220(void*);
extern "C" int func_004A3F40(char* self) {
    if (!*(u8*)(self + 0x2A)) {
        if (func_003FC1F0(func_003FBD70(), *(u16*)(self + 0x14))) {
            func_003FC200(func_003FBD70(), *(u16*)(self + 0x14));
            *(int*)(self + 0x2C) = (u16)func_003FC140(func_003FBD70());
            *(void**)(self + 0x30) = func_000D6BE0(*(int*)(self + 0x2C) << 3);
            for (int i = 0; i < *(int*)(self + 0x2C); i++) {
                int off = i << 3;
                *(f32*)(*(char**)(self + 0x30) + off) = 60.0f * func_003FC150(func_003FBD70(), (u16)i);
                *(f32*)(*(char**)(self + 0x30) + off + 4) = 60.0f * func_003FC170(func_003FBD70(), (u16)i);
            }
            *(u8*)(self + 0x2A) = 1;
        }
    }
    if (!*(u8*)(self + 0x34)) {
        if ((u8)func_000FD610(self + 0x38) == 1) {
            char* p = (char*)func_000D6BD0(0xD0);
            if (p) p = func_0033F5D0(p, self + 0x38, *(int*)(self + 0x10));
            *(char**)(self + 0x64) = p;
            *(u8*)(p + 0x94) = 0;
            *(int*)(p + 0xA4) = 0;
            *(u8*)(self + 0x34) = 1;
        }
    }
    if (!*(u8*)(self + 0x6C)) {
        if ((u8)func_000FD610(self + 0x70) == 1) {
            LoadNcpFilesFromArchive(self, self + 0x70);
            func_00216E00(self + 0x9C, func_00222FE0(self, D_00801E80));
            func_002185F0(self + 0x9C, D_00801E90, 6.0f);
            func_00217220(self + 0x9C);
            *(u8*)(self + 0x6C) = 1;
        }
    }
    if (*(u8*)(self + 0x2A) == 1 && *(u8*)(self + 0x34) == 1 && *(u8*)(self + 0x6C) == 1) {
        *(u8*)(self + 0x18) = 1;
        return 1;
    }
    return 0;
}
