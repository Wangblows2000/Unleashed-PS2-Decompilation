#include "common.h"
extern "C" int func_000FD610(void* p);
extern "C" int func_000FD720(void* p);
extern "C" void func_00222DC0(void* p);
extern "C" void LoadNcpFilesFromArchive(void* p, void* q);
extern "C" void* func_00222FE0(void* p, void* q);
extern "C" void func_00222E30(void* p, int f);
extern "C" int func_00216E00(void* p, void* q);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_002172B0(void* p);
struct L { char pad[16]; L() { func_00222DC0(this); } ~L() { func_00222E30(this, -1); } };
extern "C" void func_0068E5D0(char* self) {
    if (func_000FD610(self) != 0) {
        if (func_000FD720(self) != 0) {
            L l;
            LoadNcpFilesFromArchive(&l, self);
            if (func_00216E00(*(void**)(self + 0x2C), func_00222FE0(&l, self + 0x34)) != 0) {
                func_00216F00(*(void**)(self + 0x2C));
                func_00217140(*(void**)(self + 0x2C));
                func_00217220(*(void**)(self + 0x2C));
                func_002172B0(*(void**)(self + 0x2C));
                *(int*)(self + 0x30) = 2;
            }
        }
    }
}
