#include "common.h"
extern "C" {
void func_000D2760(void*, int);
void DisplayerBase_Destruct(void*, int);
void func_000D6BF0(void*);
void SquirrelObject_Destruct(void*, int);
void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, int);
void func_00276DE0(void*, int);
void func_002C74C0(void*, int);
void func_002C7530(void*, int);
void func_002C7590(void*, int);
void func_002C75F0(void*, int);
void func_002E1CD0(void*, int);
void func_00305810(void*, int);
void func_0030A500(void*, int);
void func_0031B510(void*, int);
}
extern "C" int func_002C7910(void* v) {
    if (v) {
        char* s = (char*)v;
        if (s) {
            func_002E1CD0(s + 0x134, -1);
            func_00305810(s + 0x12C, -1);
            func_0031B510(s + 0x128, -1);
            func_000D2760(s + 0x118, -1);
            func_002C74C0(s + 0x108, -1);
            func_002C7530(s + 0xFC, -1);
            func_000D2760(s + 0xF0, -1);
            func_002C7590(s + 0xD4, -1);
            func_002C75F0(s + 0xC8, -1);
            DisplayerBase_Destruct(s + 0x9C, -1);
            CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(s + 0x84, -1);
            SquirrelObject_Destruct(s + 0x44, -1);
            func_0030A500(s + 0x40, -1);
            func_00276DE0(s + 0x4, -1);
            func_000D6BF0(s);
        }
    }
    return 0;
}
