/* w17: ENM_NIGH 0x008DA460, 224 bytes. Clear a field of a looked-up record, then release the id at +8 through a lazily built cached manager when it is set; roles TENTATIVE. */
#include "common.h"
struct W17Mgr { u8 active; u8 pad[3]; void* tgt; };
extern "C" {
extern W17Mgr* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_009832D0[];
u8* func_008D4A50(u8* a, s32 b);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* t, s32 a, s32 b, s32 c);
}
extern "C" void CStatePiyori_vfunc02_ENM_NIGH(u8* self, u8* a) {
    u8* r = func_008D4A50(a, 2);
    if (r) *(s32*)(r + 0x70) = 0;
    s32 id = *(s32*)(self + 8);
    if (id != -1) {
        if (!D_00873264) {
            if (!D_0087414C) {
                func_002C2510(D_009832E0);
                func_00539F80(D_009832E0, (void*)func_002C2570, D_009832D0);
                D_0087414C = 1;
            }
            D_00873264 = (W17Mgr*)D_009832E0;
        }
        W17Mgr* m = D_00873264;
        if (m) {
            if (m->active) {
                if (m->tgt) {
                    func_002C5000(m->tgt, id, -1, -1);
                }
            }
        }
        *(s32*)(self + 8) = -1;
    }
}
