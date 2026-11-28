// Family template: builds a CO_@A3@_@A4@ temporary from func_@A0@(1, 1) -> func_@A1@(.., 4) -> func_@A1@(.., 0),
// calls func_@A2@(D_@A5@, temp.word14), then this->word@N0@ = D_@A5@->word@N1@ before the temporary's
// destructor. Seed ENM_DAY 0x008E1930. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct CO_@A3@_@A4@ { u32 w[5]; u32 unk14; u32 pad[6]; CO_@A3@_@A4@(void* p); ~CO_@A3@_@A4@(); };
extern "C" void* func_@A0@(s32 a, s32 b);
extern "C" void* func_@A1@(void* p, s32 n);
extern "C" void func_@A2@(void* m, u32 v);
extern "C" u8* D_@A5@;
extern "C" void func_@SELF@(u8* s) {
    CO_@A3@_@A4@ t(func_@A1@(func_@A1@(func_@A0@(1, 1), 4), 0));
    func_@A2@(D_@A5@, t.unk14);
    *(u32*)(s + @N0@) = *(u32*)(D_@A5@ + @N1@);
}
