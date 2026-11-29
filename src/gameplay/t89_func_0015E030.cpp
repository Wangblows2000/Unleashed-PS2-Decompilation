#include "common.h"
struct Ent { char* name; s32 a4; s32 a8; s32 aC; };
extern Ent D_0075AC10[];
extern Ent D_0075AC80[];
extern char D_007AD0A8[];
extern "C" void func_00116C00(void*, char*, s32);
extern "C" void func_001173B0(void*, s32);
extern "C" void func_00117E60(void*, s32, s32);
extern "C" void func_001181E0(void*, s32, s32);
extern "C" void func_00118070(void*, s32, char*);
extern "C" void func_00119B90(void*, s32, s32);
extern "C" s32 func_0015E030(void* L) {
    s32 i;
    func_00116C00(L, D_007AD0A8, -1);
    func_001173B0(L, 0);
    for (i = 0; D_0075AC10[i].name; i++) {
        func_00116C00(L, D_0075AC10[i].name, -1);
        func_00117E60(L, D_0075AC10[i].a4, 0);
        func_001181E0(L, D_0075AC10[i].a8, D_0075AC10[i].aC);
        func_00118070(L, -1, D_0075AC10[i].name);
        func_00119B90(L, -3, 0);
    }
    func_00119B90(L, -3, 0);
    for (i = 0; D_0075AC80[i].name; i++) {
        func_00116C00(L, D_0075AC80[i].name, -1);
        func_00117E60(L, D_0075AC80[i].a4, 0);
        func_001181E0(L, D_0075AC80[i].a8, D_0075AC80[i].aC);
        func_00118070(L, -1, D_0075AC80[i].name);
        func_00119B90(L, -3, 0);
    }
    return 1;
}
