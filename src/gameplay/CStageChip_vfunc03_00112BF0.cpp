#include "common.h"
struct G { char pad[0x18]; char* p; };
struct T { char pad0[0x20]; s32 st; char pad1[0x60-0x24]; s32 n; s32 m; char pad2[0xF8-0x68]; char sub[0x170-0xF8]; char v[0x20]; s32 flag; };
extern G* D_00872CE8;
extern "C" s32 func_000DAA30(void* s);
extern "C" f32 func_002F60D0(void* a, void* b);
extern "C" void func_000DAB40(void* s, f32 f);
extern "C" void func_00112C90();
extern "C" void func_00114ED0(T* t, f32 f, s32 n, s32 m);
extern "C" void CStageChip_vfunc03(T* t, f32 f) {
    if (t->flag) {
        if (func_000DAA30(t->sub)) {
            t->flag = 0;
            t->st = 1;
            func_000DAB40(t->sub, func_002F60D0(D_00872CE8->p + 0x2DC, t->v));
        }
    } else {
        func_00112C90();
        if (t->n > 0) func_00114ED0(t, f, t->n, t->m);
    }
}
/* CStageChip_vfunc03 was func_00112BF0 (address 0x00112BF0); evidence: analysis/naming/names.csv */
