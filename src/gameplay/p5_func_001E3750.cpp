#include "common.h"
struct Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(Str16* self, const char* s);
extern "C" void func_000D2760(Str16* self, s32 flags);
extern "C" const char* D_00871078;
extern "C" void func_001856D0(void* self, s32 id);
extern "C" void func_0016EEA0(void* self, Str16* s);
extern "C" void func_0016EB80(void* self, void* p, s32 f);
struct Obj001E3750 {
    char pad0[0xDC8];
    void* pDC8;
    char padDCC[4];
    bool bDD0;
    bool bDD1;
    char padDD2[0xEA4 - 0xDD2];
    void* pEA4;
    char vEA8[4];
    bool flagA() { return pDC8 != 0 ? bDD0 : false; }
    bool flagB() { return pDC8 != 0 ? bDD1 : false; }
    bool flagC() { return pEA4 == 0 ? flagB() : bDD1; }
};
extern "C" s32 func_001E3750(Obj001E3750* self) {
    if (self->pDC8 != 0 && self->flagA()) {
        func_001856D0(self, 0x2B);
        Str16 tmp;
        func_000DCC90(&tmp, D_00871078);
        func_0016EEA0(self, &tmp);
        func_000D2760(&tmp, -1);
        if (self->flagC()) func_001856D0(self, 0x2F);
        func_0016EB80(self, self->vEA8, 1);
        return 1;
    }
    return 0;
}
