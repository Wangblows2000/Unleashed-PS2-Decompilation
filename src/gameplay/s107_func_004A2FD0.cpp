#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
extern "C" void BasicString_AssignCStr(void* d, void* s);
extern "C" void func_00232C20(void* d, void* s);
extern "C" void SquirrelObject_GetValueInt(void* d, void* a, void* b);
extern "C" void* func_001F5580(void* d, void* s);
extern "C" void SquirrelObject_Destruct(void* d, s32 f);
extern char D_00801D00[], D_00801DC0[], D_00801DB8[], D_00801DE0[];
extern "C" char* TCredit_GetTextureArchivePath(char* self, void* a1) {
    M10 loc;
    BasicString_AssignCStr(self + 0x3E4, D_00801D00);
    func_00232C20(self + 0x3E4, D_00801DC0);
    SquirrelObject_GetValueInt(&loc, self + 0x210, a1);
    func_00232C20(self + 0x3E4, func_001F5580(&loc, D_00801DB8));
    SquirrelObject_Destruct(&loc, -1);
    func_00232C20(self + 0x3E4, D_00801DE0);
    if (*(u32*)(self + 0x3E4) & 1) return *(char**)(self + 0x3EC);
    return self + 0x3E5;
}
/* TCredit_GetTextureArchivePath was func_004A2FD0 (address 0x004A2FD0); evidence: analysis/naming/names.csv */
