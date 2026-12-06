/* w17: ENM_NIGH 0x0096FD40, 212 bytes. Zero two fields, set an owner flag unless a word is set, two state helpers, then pick a state id 10 or 9 from the handler state and call a blend helper with 1.0; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" void func_00969780(u8* o, s32 a);
extern "C" void func_009695F0(u8* o, s32 a);
extern "C" s32 func_0039CC40(u8* p);
extern "C" void func_00969BF0(u8* o, s32 id, s32 b, s32 c, f32 t);
extern "C" void EnmSpooky_CStateDeath_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(u32*)(self + 0x60) = 0;
    *(u32*)(self + 0x5C) = 0;
    if (*(s32*)(o + 0xA40) == 0) {
        *(s32*)(o + 0xA0C) = 1;
    }
    func_00969780(o, 2);
    func_009695F0(o, 3);
    if (*(s32*)(o + 0xA10) == 0) {
        if (func_0039CC40(*(u8**)(o + 0x594)) == 7 || func_0039CC40(*(u8**)(o + 0x594)) == 10) {
            func_00969BF0(o, 10, 1, 0, 1.0f);
        } else {
            func_00969BF0(o, 9, 1, 0, 1.0f);
        }
    }
}
