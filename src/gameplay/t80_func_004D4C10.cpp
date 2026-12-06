#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct P004D4C10 { s32 w[14]; };
extern "C" u8 D_0085C970[];
extern "C" u8 D_0085C9A0[];
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00898760[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000E5540(void*, s32);
void Gimmick_Construct2(u8*, P004D4C10*, void*);
C_0084A2C0 func_001F9D00(const void*);
void func_001F80F0(u8*, const C_0084A2C0&);
}
inline void* GetMgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898760);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" u8* GimSonicCollision_Construct(u8* p, P004D4C10* a) {
    Gimmick_Construct2(p, a, func_000E5540(GetMgr(), 8));
    *(void**)(p + 0x1C) = D_0085C970;
    *(void**)(p + 0x48) = D_0085C9A0;
    *(P004D4C10*)(p + 0x170) = *a;
    *(s32*)(p + 0x1A8) = 0;
    func_001F80F0(p, func_001F9D00(p + 0xC0));
    return p;
}
/* GimSonicCollision_Construct was func_004D4C10 (address 0x004D4C10); evidence: analysis/naming/names.csv */
