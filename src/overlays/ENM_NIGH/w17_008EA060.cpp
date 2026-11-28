/* w17: ENM_NIGH 0x008EA060, 236 bytes. Run five per-frame helpers on the object, apply it to the cached manager (lazily built) with a member and block, then count a frame counter and set a flag bit from the third frame on; roles TENTATIVE. */
#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983560[];
void func_008EA330(u8* self, f32 f);
void func_008EA160(u8* self, f32 f);
void func_008E94F0(u8* self);
void func_00279180(u8* self);
void func_002784C0(u8* self);
void func_002AF3C0(void* p);
void func_002AFA30(void* p, s32 a, void* q);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF400(void* p, s32 f);
void func_0023B010(u8* self, void* q);
}
extern "C" void func_008EA060(u8* self, f32 dt) {
    func_008EA330(self, dt);
    func_008EA160(self, dt);
    func_008E94F0(self);
    func_00279180(self);
    func_002784C0(self);
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983560);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    func_002AFA30(D_00873234, *(s32*)(self + 0x700), self + 0x4D0);
    func_0023B010(self, self + 0x4D0);
    s32 c = *(s32*)(self + 0x704);
    if (c != 0) {
        c = c + 1;
        *(s32*)(self + 0x704) = c;
        if (c > 2) {
            *(u16*)(self + 4) = *(u16*)(self + 4) | 1;
        }
    }
}
