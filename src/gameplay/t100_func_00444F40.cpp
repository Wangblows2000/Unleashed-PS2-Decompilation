#include "common.h"
extern "C" char D_007FAB90[];
extern "C" char D_007FA9B0[];
extern "C" char D_007FA9F0[];
extern "C" char D_007FA8C0[];
extern "C" char D_007FAA18[];
extern "C" char D_007FA890[];
extern "C" s32 D_0087F7B4[];
extern "C" u8 D_00850390[];
extern "C" void LoadNcpFilesFromArchive(void* p);
extern "C" void* func_00222FE0(void* p, char* s);
extern "C" void func_00216E00(void* a, void* b);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_002194A0(void* t, void* a, char* s, void* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* t, s32 n);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_00218A70(void* a, char* s, char* t, u32 i);
struct S8 { u32 a, b; };
extern "C" void func_00444F40(char* self, char* p) {
    S8 ta;
    S8 tb;
    if (*(s32*)(p + 0x18) < 0x20) return;
    LoadNcpFilesFromArchive(*(void**)(self + 0xC));
    func_00216E00(self + 0x824, func_00222FE0(*(void**)(self + 0xC), D_007FAB90));
    func_00216F00(self + 0x824);
    func_00217140(self + 0x824);
    func_00217220(self + 0x824);
    func_002194A0(&ta, self + 0x824, D_007FA9B0, D_007FA8C0, 1);
    *(void**)&ta = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&ta, 0);
    func_002194A0(&tb, self + 0x824, D_007FA9F0, D_007FA8C0, 1);
    *(void**)&tb = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&tb, 0);
    func_00217920(self + 0x824, D_007FA9B0);
    func_00217920(self + 0x824, D_007FA9F0);
    s32 x = D_0087F7B4[0];
    s32 tab[7] = { 0, 1, 2, 3, 4, 5, 6 };
    for (u32 i = 0; i < 7; i++) {
        if (x == tab[i]) {
            func_00218A70(self + 0x824, D_007FA9F0, D_007FAA18, i);
            func_00218A70(self + 0x824, D_007FA9F0, D_007FA890, i);
            return;
        }
    }
}
