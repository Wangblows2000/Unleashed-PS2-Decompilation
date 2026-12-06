#include "common.h"
struct Obj { char pad[0x28]; s32 n28; };
struct P { char pad[0xA40]; u8 bA40; };
struct S { char pad[4]; u16 h4; char pad2[0x50 - 6]; P* p50; };
extern "C" Obj* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" Obj D_00874500[];
extern "C" char D_00890FB0[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_003B5D50(P* p);
extern "C" void func_003B6110(P* p);
extern "C" s32 func_003B6120(P* p);
extern "C" void func_003B52E0(S* s, f32 f);
extern "C" void func_003A8590(P* p, f32 f);
static inline Obj* inst() {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
static inline bool busy(S* s) {
    s32 a = inst()->n28 == 4;
    if (a && s->p50->bA40) return true;
    return false;
}
extern "C" void CsdDisp_vfunc03(S* s, f32 dt) {
    if (busy(s)) return;
    func_003B5D50(s->p50);
    func_003B6110(s->p50);
    if (s->h4 & 4) return;
    s32 a = inst()->n28 == 4;
    if (a && func_003B6120(s->p50)) func_003B52E0(s, dt);
    func_003A8590(s->p50, dt);
}
/* CsdDisp_vfunc03 was func_003B5FA0 (address 0x003B5FA0); evidence: analysis/naming/names.csv */
