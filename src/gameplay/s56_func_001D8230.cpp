#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(void* d, void* s);
extern "C" u8 func_001D7D80(void* t, int* out, void* v, f32 f);
extern "C" u8 func_001D8350(void* t, int out, void* v, int z);
extern "C" u8 func_001D8230(void* self, void* a1, f32 f) {
    int out;
    u8 r;
    {
        C_0084A2C0 v1;
        func_001F9760(&v1, a1);
        r = func_001D7D80(self, &out, &v1, f);
    }
    if (!r) return 0;
    C_0084A2C0 v2;
    func_001F9760(&v2, a1);
    return func_001D8350(self, out, &v2, 0);
}
