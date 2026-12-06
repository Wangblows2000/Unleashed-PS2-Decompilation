#include "common.h"
struct Obj { char pad[0x10]; };
struct G { char pad[0xC4]; s32 v; };
extern Obj D_00877120[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern G* D_00872F48;
extern char D_0087C7A0[];
extern "C" void TMainTask_Construct(void* o);
extern "C" void func_00539F80(void* o, void* f, void* d);
extern "C" void TMainTask_Destruct();
extern "C" void* func_000E5540(void* p, s32 n);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* TObjCamera_Construct(void* p, void* a, void* b);
extern "C" void func_000F5CD0(void* p);
extern "C" s32 func_0010BB70(void* p);
extern "C" void* TObjCamera_Create(void* a0, void* a1) {
    void* s2;
    if (a0) {
        s2 = a0;
    } else {
        if (!D_00872CD8) {
            if (!D_00872C48) {
                TMainTask_Construct(D_00877120);
                func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_0087C7A0);
                D_00872C48 = 1;
            }
            D_00872CD8 = D_00877120;
        }
        s2 = func_000E5540(D_00872CD8, 0xD);
    }
    void* s1 = func_000D6BD0(0x620);
    if (s1) s1 = TObjCamera_Construct(s1, s2, a1);
    if (s1) func_000F5CD0(s1);
    D_00872F48->v = func_0010BB70((char*)s1 + 0x20);
    return s1;
}
/* TObjCamera_Create was func_000F5150 (address 0x000F5150); evidence: analysis/naming/names.csv */
