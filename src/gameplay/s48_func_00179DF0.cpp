#include "common.h"
extern "C" char D_0084C1D0[];
extern "C" char D_0084C200[];
extern "C" char D_00877120[];
extern "C" char D_0087FDC0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void CPlayer_Construct(void*);
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CPlayerSpeed_CPostPlayer { public: char pad[0x24]; CC_CPlayerSpeed_CPostPlayer(void*, void*); };
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* func_000E5540(void*, int);
inline void* getS() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_0087FDC0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* CPlayerSpeed_Construct(char* self) {
    CPlayer_Construct(self);
    *(void**)(self + 0x1C) = D_0084C1D0;
    *(void**)(self + 0x48) = D_0084C200;
    *(s8*)(self + 0x370) = 0;
    *(s32*)(self + 0x374) = 0;
    *(s32*)(self + 0x378) = 0;
    *(s32*)(self + 0x37C) = 0;
    *(s32*)(self + 0x380) = 0;
    *(s32*)(self + 0x384) = 0;
    *(CC_CPlayerSpeed_CPostPlayer**)(self + 0x384) = new CC_CPlayerSpeed_CPostPlayer(func_000E5540(getS(), 0xF), self);
    return self;
}
/* CPlayerSpeed_Construct was func_00179DF0 (address 0x00179DF0); evidence: analysis/naming/names.csv */
