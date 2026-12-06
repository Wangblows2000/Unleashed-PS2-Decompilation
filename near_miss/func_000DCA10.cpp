// near miss: 34/80 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
extern "C" void* Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_000D6700(void*);
extern "C" void BasicString_AssignCStr(void*, const char*);
extern "C" void func_00504520(void*, char*, s32, void*, s32, s32, s32);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void* func_00509280(char*, void*, s32);
extern "C" s32 func_0051ED40(s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_005091C0();
extern "C" char* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" char D_00877240[];
extern "C" char D_0087C230[];
extern "C" void* D_00815CA0[];
struct HDCA10 { s32 m0; char* m4; };
struct SDCA10 {
    char pad0[0xC];
    HDCA10* pC;
    s32 m10;
    s32 m14;
    char pad18[4];
    void* m1C;
};
static inline char* GetDCA10() {
    if (D_00873C08 == 0) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)func_005091C0, D_0087C230);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
extern "C" void NepsTexture_vfunc02(SDCA10* self, const char* name, void* a, void* b) {
    BasicString_AssignCStr(self, name);
    s32 n = func_0051ED40(1);
    self->pC = (HDCA10*)Heap_Alloc(n, 0, 0, 0);
    func_0067ECC8(self->pC, 0, n);
    self->pC->m0 = 1;
    char* d = (char*)self->pC + 8;
    self->pC->m4 = d;
    func_00504520(a, d, 0, b, 1, 1, 2);
    void* r = func_00509280(GetDCA10(), self->pC, 0);
    self->m1C = r;
    if (r != D_00815CA0[0]) {
        if (self->pC) {
            func_000D6700(self->pC);
            self->pC = 0;
        }
    }
    self->m10 = 1;
    self->m14 = 1;
}
/* NepsTexture_vfunc02 was func_000DCA10 (address 0x000DCA10); evidence: analysis/naming/names.csv */
