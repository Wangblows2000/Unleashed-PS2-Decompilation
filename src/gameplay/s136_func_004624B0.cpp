#include "common.h"
extern "C" char D_007FC310[];
extern "C" char D_007FC320[];
extern "C" char D_007FC328[];
extern "C" int func_00216E60(void*);
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
extern "C" int func_000FDA10(void*, int);
extern "C" void LoadNcpFilesFromArchive(void*, int);
extern "C" int func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, int);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00462950(void*);
extern "C" void func_00463020(void*, int);
extern "C" void func_00463370(void*, int);
extern "C" void func_004629A0(void*);
extern "C" void func_004632F0(void*, int);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007FC320, D_007FC328, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004624B0(char* self) {
    if (func_00216E60(*(char**)(self + 0x50) + 0x38) == 0) {
        char* r = self + 0x5C;
        if (func_000FD610(r) != 0 && func_000FD720(r) != 0) {
            int f = (*(*(u8**)(self + 0x50) + 4) & 1) != 0;
            int v = func_000FDA10(r, 0);
            char* q = *(char**)(self + 0x50) + 0x50;
            LoadNcpFilesFromArchive(q, v);
            int w = func_00222FE0(q, D_007FC310);
            func_00216E00(*(char**)(self + 0x50) + 0x38, w);
            func_00216F00(*(char**)(self + 0x50) + 0x38);
            func_00217140(*(char**)(self + 0x50) + 0x38);
            func_00217220(*(char**)(self + 0x50) + 0x38);
            CSDLIB_RCPtr_CSDLIB_CScene a(*(char**)(self + 0x50) + 0x38);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_00462950(self);
            func_00463020(*(char**)(self + 0x50), 1);
            func_00463370(self, 0);
            func_004629A0(self);
            func_00217220(*(char**)(self + 0x50) + 0x38);
            if (f != 0) func_004632F0(self, 1);
        }
    }
}
