#include "common.h"
extern "C" char D_007F5810[];
extern "C" void func_000DCC90(void* o, void* s);
extern "C" s32 func_001659E0(void* a, void* b);
extern "C" void func_000F98C0(void* o, void* e);
extern "C" void func_003F59A0(void* out, char* obj, void* k1, void* k2) {
    if (*(char**)(obj + 0x104) == 0) { func_000DCC90(out, D_007F5810); return; }
    s32 i;
    if (*(s32*)(obj + 0x108) == 0) { func_000DCC90(out, D_007F5810); return; }
    i = 0;
    goto test;
body:
    {
        s32 off = i * 36;
        if (func_001659E0(*(char**)(obj + 0x104) + off + 0xC, k1)) {
            if (func_001659E0(*(char**)(obj + 0x104) + off + 0x18, k2)) {
                func_000F98C0(out, *(char**)(obj + 0x104) + off);
                return;
            }
        }
    }
    i++;
test:
    if (i < *(s32*)(obj + 0x108)) goto body;
    func_000DCC90(out, D_007F5810);
}
