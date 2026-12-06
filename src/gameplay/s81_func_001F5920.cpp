#include "common.h"
extern "C" char D_00877F70[]; 
extern "C" void func_001F46C0(void* p);
extern "C" void func_001F48E0(void* p, int a);
extern "C" void func_001F4700(void* p, int a);
extern "C" void SquirrelObject_CopyConstruct(void* d, void* s);
extern "C" int func_0011C7A0(void* g, void* a);
extern "C" int func_0011C770(void* g, void* a, int b, int c, int d);
extern "C" void func_00119B60(void* g, int a);
extern "C" int func_00681AF0(void* a);
extern "C" void* D_00872F70;
extern "C" int func_001F5920(void* self, u16* a, int b) {
    char tmp[16];
    func_001F46C0(tmp);
    if (*a == 0xFAFA) {
        if (func_0011C7A0(D_00872F70, a) >= 0) {
            func_001F48E0(tmp, -1);
            func_00119B60(D_00872F70, 1);
            SquirrelObject_CopyConstruct(self, tmp);
            func_001F4700(tmp, -1);
            return 0;
        }
    } else {
        int r = func_00681AF0(a);
        if (func_0011C770(D_00872F70, a, r, b, 1) >= 0) {
            func_001F48E0(tmp, -1);
            func_00119B60(D_00872F70, 1);
            SquirrelObject_CopyConstruct(self, tmp);
            func_001F4700(tmp, -1);
            return 0;
        }
    }
    func_001F4700(tmp, -1);
}
