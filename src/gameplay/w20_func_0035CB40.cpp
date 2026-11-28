// Fetches the func_00170A40 instance; when func_001DD5C0 says it is not active, calls func_001DCE50 with 1, otherwise func_001D7B20 and func_00183050 with 1.0.
// Names unknown.
#include "common.h"
extern "C" void* func_00170A40();
extern "C" int func_001DD5C0(void* p);
extern "C" void func_001DCE50(void* p, int a);
extern "C" void func_001D7B20(void* p);
extern "C" void func_00183050(void* p, f32 v);
extern "C" void func_0035CB40() {
    void* v = func_00170A40();
    if (!func_001DD5C0(v)) func_001DCE50(v, 1);
    else {
        func_001D7B20(v);
        func_00183050(v, 1.0f);
    }
}
