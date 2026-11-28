/* w17: ENM_NIGH 0x0093F6A0, 140 bytes. Resolve a handle twice, then configure an embedded member of the object at +0x594 through helper calls; roles TENTATIVE. */
#include "common.h"
extern u8 D_0097E850[];
extern u8 D_0097E820[];
extern "C" u8* func_000FDA10(void* p, s32 a);
extern "C" void func_0028FBF0(u8* p, s32 a);
extern "C" void func_0028FEC0(u8* p, void* a);
extern "C" void func_0028FF10(u8* p, void* a);
extern "C" void func_0028FAF0(u8* p, s32 a);
extern "C" void func_0039C140(u8* p, s32 a);
extern "C" void func_0093F6A0(u8* self, void* h) {
    u8* r = func_000FDA10(func_000FDA10(h, 0), 0);
    func_0028FBF0(*(u8**)(self + 0x594) + 0x20, *(s32*)(r + 0x14));
    func_0028FEC0(*(u8**)(self + 0x594) + 0x20, D_0097E850);
    func_0028FF10(*(u8**)(self + 0x594) + 0x20, D_0097E820);
    func_0028FAF0(*(u8**)(self + 0x594) + 0x20, 0);
    func_0039C140(*(u8**)(self + 0x594), 0);
}
