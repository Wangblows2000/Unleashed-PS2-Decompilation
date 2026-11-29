#include "common.h"
struct F4FDBE0 { char pad[0x24]; s32 v; };
struct E4FDBE0 { char hdr[0x20]; F4FDBE0 sub[6]; char pad[0x14]; };
extern "C" void func_004FE090(E4FDBE0* s, s32* p);
extern "C" s32 func_004F73E0(E4FDBE0* s, s32* p);
extern "C" s32 func_004F7930(s32 v);
extern "C" void func_004FDBE0(E4FDBE0* s, s32* p) {
    if (*p) {
        func_004FE090(s, p);
    } else {
        s32 k = func_004F7930(func_004F73E0(s, p));
        F4FDBE0* a = (F4FDBE0*)((int)s + k * 0x124 + 0x20);
        ((F4FDBE0*)((int)a + *(s32*)((char*)s + 0x18) * 0x28))->v = 0;
    }
}
