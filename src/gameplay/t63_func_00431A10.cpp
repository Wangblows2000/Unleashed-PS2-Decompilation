#include "common.h"
extern "C" void func_001F9760(void* a, const void* b);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_001F9D00(const void*);
extern "C" C_0084A2C0 func_001F9CF0(const void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00431A10(char* o) {
    C_0084A2C0 e = func_000ED300(func_001F9D00(o + 0xC0), func_0016F6D0(func_001F93C0(func_001F9CF0(o + 0xC0)), 3.4f));
    return e;
}
