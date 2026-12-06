#include "common.h"
struct P { char p[0x4C]; u8 f4C; };
struct Q { char p[0x34]; P* f34; };
class UnkVirt_00330A60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 v3(); virtual void v4(); virtual void v5(); virtual void v6();
    Q* f4;
};
extern "C" void func_000D0230(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_000D02D0();
extern "C" char D_00874500[];
extern "C" char D_008869D0[];
extern "C" char D_00872C04;
extern "C" char* D_00872C08;
extern s32 D_008709A4;
extern u8 D_00871A3C;
extern "C" char D_007D4F38[];
extern "C" s32 func_00330D70(UnkVirt_00330A60*);
extern "C" void func_005332D0(s32, s32, void*);
extern "C" void func_000D93D0(UnkVirt_00330A60*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520();
extern "C" void func_000D9250(UnkVirt_00330A60*, s32);
extern "C" s32 MLastResult_vfunc01(UnkVirt_00330A60* t) {
    s32 res = 0;
    t->v6();
    for (s32 n = D_008709A4; !!n && res == 0; n--) {
        if (D_008709A4 != 0) {
            res = t->v3();
            D_008709A4--;
        } else {
            res = func_00330D70(t);
        }
        P* p = t->f4->f34;
        if (p && (p->f4C & 1)) {
            if (D_00872C08 == 0) {
                if (D_00872C04 == 0) {
                    func_000D0230(D_00874500);
                    func_00539F80(D_00874500, func_000D02D0, D_008869D0);
                    D_00872C04 = 1;
                }
                D_00872C08 = D_00874500;
            }
            s32 c = *(s32*)(D_00872C08 + 0x28) == 0x19;
            if (c && D_00871A3C) func_005332D0(6, 0x1C, D_007D4F38);
        }
        func_000D93D0(t);
    }
    t->v4();
    func_000D0780();
    if (func_000D06B0(0) && !res) {
        res = 3;
        func_000D0520();
        func_000D9250(t, 0xC);
    }
    return res;
}
/* MLastResult_vfunc01 was func_00330A60 (address 0x00330A60); evidence: analysis/naming/names.csv */
