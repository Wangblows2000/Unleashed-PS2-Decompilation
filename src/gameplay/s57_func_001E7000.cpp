#include "common.h"
extern "C" void func_001F9760(void*, void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(void* q) { func_001F9760(this, q); } virtual ~C_0084A2C0() {} };
extern "C" u8 func_001D7D80(f32, void*, void*, const C_0084A2C0&);
extern "C" u8 func_001D8350(void*, void*, const C_0084A2C0&, int);
extern "C" int func_001856C0(void*, int);
extern "C" bool func_001E7000(char* s, void* q, f32 f) {
    bool r = false;
    void* p;
    if (func_001D7D80(f, s, &p, C_0084A2C0(q))) {
        if (func_001D8350(s, p, C_0084A2C0(q), 0)) r = true;
    }
    if (func_001856C0(s, 0x30)) {
        if (r) *(void**)(s + 0x11F0) = p;
        else *(void**)(s + 0x11F0) = 0;
    }
    return r;
}
