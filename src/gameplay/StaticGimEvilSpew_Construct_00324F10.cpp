#include "common.h"
struct W19M { u32 d[8]; };
struct W19B { u32 d[4]; };
extern W19M D_00877120;
extern W19B D_008868A0;
extern W19M* D_00872CD8;
extern s8 D_00872C48;
extern "C" u8 D_00854370[];
extern "C" void TMainTask_Construct(W19M* m);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(W19M* m, int a);
extern "C" void TObject_Construct(void* t, int a);
extern "C" void DisplayerBase_Construct2(void* t);
extern "C" void __construct_array(void* a, void* b, void* c, int n, int m);
extern "C" void func_000D2990(void* a, void* b, int c, void* d, int e);
extern "C" void func_003252E0(void* t);
extern "C" void func_00325430(void* t);
extern "C" u8 D_003D7AB0[], D_003D7AE0[], D_000DA100[], D_000DA130[], D_0075F9D8[];
extern "C" void* StaticGimEvilSpew_Construct(char* t) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008868A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    TObject_Construct(t, func_000E5540(D_00872CD8, 3));
    *(void**)(t + 0x1C) = D_00854370;
    DisplayerBase_Construct2(t + 0x20);
    __construct_array(t + 0x4C, D_003D7AB0, D_003D7AE0, 0x20, 2);
    __construct_array(t + 0x8C, D_000DA100, D_000DA130, 0x18, 2);
    func_000D2990(t + 0x20, t, 4, D_0075F9D8, 0x7D0);
    func_003252E0(t);
    func_00325430(t);
    return t;
}
/* StaticGimEvilSpew_Construct was func_00324F10 (address 0x00324F10); evidence: analysis/naming/names.csv */
