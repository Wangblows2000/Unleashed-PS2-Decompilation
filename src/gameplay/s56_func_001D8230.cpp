#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void func_001F9760(void* d, void* s);
extern "C" u8 func_001D7D80(void* t, int* out, void* v, f32 f);
extern "C" u8 func_001D8350(void* t, int out, void* v, int z);
extern "C" u8 func_001D8230(void* self, void* a1, f32 f) {
    int out;
    u8 r;
    {
        CVector v1;
        func_001F9760(&v1, a1);
        r = func_001D7D80(self, &out, &v1, f);
    }
    if (!r) return 0;
    CVector v2;
    func_001F9760(&v2, a1);
    return func_001D8350(self, out, &v2, 0);
}
