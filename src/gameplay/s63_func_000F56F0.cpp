#include "common.h"
extern "C" {
extern u8 D_0084A940[]; extern u8 D_0084A970[]; extern u8 D_0084A98C[]; extern u8 D_0084A820[];
extern s32 D_00872D4C; extern s8 D_00872D48; extern char D_0087C790[];
void func_000F60D0(); void func_000F5FD0(char*); void func_000FAF80(char*);
void func_005396D0(void*, void (*)(), int, int); void func_000E5E20();
void func_000F5240(char*, int); void CStateMachineBase_Destruct(char*, int); void CMessageActor_Destruct(char*, int);
void TObject_Destruct(char*, int); void func_000D6BF0(char*);
char* TObjCamera_Destruct(char* p, s16 f) {
    if (p) {
        *(void**)(p + 0x1C) = D_0084A940;
        *(void**)(p + 0x48) = D_0084A970;
        *(void**)(p + 0x4C) = D_0084A98C;
        func_000F60D0();
        func_000F5FD0(p);
        if (*(u8*)(p + 0xAC)) {
            if (D_00872D4C > 0) {
                if (--D_00872D4C == 0) { func_000FAF80(D_0087C790); D_00872D48 = 0; }
                p[0xAC] = 0;
            }
        }
        func_005396D0(p + 0x200, func_000E5E20, 0x50, 4);
        if (p + 0xE0) func_000F5240(p + 0xE0, 0);
        if (p + 0x4C) { *(void**)(p + 0x4C) = D_0084A820; CStateMachineBase_Destruct(p + 0x4C, 0); }
        CMessageActor_Destruct(p + 0x20, 0);
        TObject_Destruct(p, 0);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
}
/* TObjCamera_Destruct was func_000F56F0 (address 0x000F56F0); evidence: analysis/naming/names.csv */
