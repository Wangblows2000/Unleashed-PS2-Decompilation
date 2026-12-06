/* w17: ENM_NIGH 0x00937CA0, 256 bytes. Run a base helper; when the argument is zero, take a discarded vector temporary from a member and, if the flag at +0x1460 is set, clear it and release the id at +0x1464 through a lazily built cached manager and reset it to -1; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Mgr { u8 active; u8 pad[3]; void* tgt; };
extern "C" {
extern W17Mgr* D_00873264;
extern s8 D_0087414C;
extern u8 D_009832E0[];
extern u8 D_009838A8[];
CVector_ENM_NIGH func_001F9D00(void* p);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* t, s32 a, s32 b, s32 c);
}
extern "C" void func_001F8120(void* p);
extern "C" void func_00937CA0(u8* self, s32 v) {
    func_001F8120(self);
    if (v) return;
    func_001F9D00(self + 0xC0);
    if (*(s32*)(self + 0x1460) == 0) return;
    *(s32*)(self + 0x1460) = 0;
    s32 id = *(s32*)(self + 0x1464);
    if (id != -1) {
        if (!D_00873264) {
            if (!D_0087414C) {
                func_002C2510(D_009832E0);
                func_00539F80(D_009832E0, (void*)func_002C2570, D_009838A8);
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
        *(s32*)(self + 0x1464) = -1;
    }
}
