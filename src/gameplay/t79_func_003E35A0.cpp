#include "common.h"
extern "C" char D_007F4C28[];
extern "C" char D_007F4C48[];
extern "C" char D_007F4C38[];
extern "C" char D_007F4C58[];
extern "C" char D_007F4C68[];
extern "C" s32 func_00216E60(void* p);
extern "C" s32 func_002173B0(void* p, void* k);
extern "C" void func_003E2F70(void* s);
struct S { char pad[0x4FC]; char m4FC[0x924 - 0x4FC]; s32 i924; u8 b928; };
static inline bool chk(char* p) {
    if (!func_00216E60(p)) return true;
    if (!func_002173B0(p, D_007F4C28)) return false;
    if (!func_002173B0(p, D_007F4C48)) return false;
    if (!func_002173B0(p, D_007F4C38)) return false;
    if (!func_002173B0(p, D_007F4C58)) return false;
    if (!func_002173B0(p, D_007F4C68)) return false;
    return true;
}
extern "C" void func_003E35A0(S* s) {
    if (chk(s->m4FC)) {
        func_003E2F70(s);
        s->b928 = 1;
        if (s->b928) s->i924++;
        else s->i924--;
    }
}
