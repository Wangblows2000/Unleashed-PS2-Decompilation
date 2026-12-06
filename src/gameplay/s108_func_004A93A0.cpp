#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void TMainTask_Destruct();
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0*);
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_008983A0[];
extern "C" u8 D_0085BB40[];
extern "C" u8 D_0085BB70[];
struct O { char p0[0x1C]; void* v1c; char p1[0x28]; void* v48; char p2[368-0x4C]; int w[15]; };
extern "C" O* GimEntrExit_Construct(O* self, int* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008983A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    self->v1c = D_0085BB40;
    self->v48 = D_0085BB70;
    int* d = self->w; int n = 15;
    do { *d = *src; src++; d++; n--; } while (n > 0);
    *((u8*)self + 428) = 0;
    {
        C_0084A2C0 t = func_001F9D00((char*)self + 0xC0);
        func_001F80F0(self, &t);
    }
    return self;
}
/* GimEntrExit_Construct was func_004A93A0 (address 0x004A93A0); evidence: analysis/naming/names.csv */
