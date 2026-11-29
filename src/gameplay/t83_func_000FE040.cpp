#include "common.h"
class CO_000DCC90_000D2760 {
public:
    u32 w0;
    u32 w4;
    char* p8;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
    const char* c_str() const { return (w0 & 1) ? p8 : (const char*)this + 1; }
};
typedef CO_000DCC90_000D2760 Str;
extern "C" void func_000FDDD0(Str* s);
extern "C" void func_000FDC40(Str* s);
extern "C" void* func_0015BE80(const char* s, s32* out);
extern "C" s32 func_0015C0A0(void* h, const char* s);
extern "C" void func_0015C020(void* h);
struct E0FE040 { char pad[8]; const char* name; char padC[0x2C - 0xC]; };
struct S0FE040 { char pad[0x1C]; s32 n; E0FE040* arr; };
extern "C" s32 func_000FE040(S0FE040* s, const char* name) {
    Str key(name);
    func_000FDDD0(&key);
    func_000FDC40(&key);
    s32 tmp;
    void* h = func_0015BE80(key.c_str(), &tmp);
    s32 r = -1;
    for (s32 i = 0; i < s->n; i++) {
        Str e(s->arr[i].name);
        func_000FDDD0(&e);
        if (func_0015C0A0(h, e.c_str())) {
            r = i;
            break;
        }
    }
    func_0015C020(h);
    return r;
}
