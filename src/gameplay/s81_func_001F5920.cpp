#include "common.h"
extern "C" char D_00877F70[]; 
extern "C" void SquirrelObject_Construct(void* p);
extern "C" void func_001F48E0(void* p, int a);
extern "C" void SquirrelObject_Destruct(void* p, int a);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" int func_0011C7A0(void* g, void* a);
extern "C" int sq_compile_Wrapper(void* g, void* a, int b, int c, int d);
extern "C" void func_00119B60(void* g, int a);
extern "C" int func_00681AF0(void* a);
extern "C" void* D_00872F70;
extern "C" int SquirrelObject_CompileScript(void* self, u16* a, int b) {
    char tmp[16];
    SquirrelObject_Construct(tmp);
    if (*a == 0xFAFA) {
        if (func_0011C7A0(D_00872F70, a) >= 0) {
            func_001F48E0(tmp, -1);
            func_00119B60(D_00872F70, 1);
            SquirrelObject_CopyConstruct(self, tmp);
            SquirrelObject_Destruct(tmp, -1);
            return 0;
        }
    } else {
        int r = func_00681AF0(a);
        if (sq_compile_Wrapper(D_00872F70, a, r, b, 1) >= 0) {
            func_001F48E0(tmp, -1);
            func_00119B60(D_00872F70, 1);
            SquirrelObject_CopyConstruct(self, tmp);
            SquirrelObject_Destruct(tmp, -1);
            return 0;
        }
    }
    SquirrelObject_Destruct(tmp, -1);
}
/* SquirrelObject_CompileScript was func_001F5920 (address 0x001F5920); evidence: analysis/naming/names.csv */
