#include "common.h"
class CO_000DCC90_000D2760 {
public:
    char pad[0xC];
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct G36EC40 { char pad[0x369C]; s32 cur; char pad2[0x3C94 - 0x36A0]; s32 tab[7]; };
extern "C" G36EC40* func_00420340(void);
extern "C" s32 func_00119AD0(void* o);
extern "C" void func_001192E0(void* o, s32 i, const char** out);
extern "C" Str func_000F98C0(const Str& s);
extern "C" void func_0036D590(void* self, const Str& s, s32* out);
inline s32 lookup(s32 i) {
    if (i < 0 || i > 6) return 0;
    return func_00420340()->tab[i];
}
extern "C" s32 func_0036EC40(void* self, void* o) {
    s32 n = func_00119AD0(o);
    if (n == 2) {
        s32 out;
        const char* v = 0;
        if (n >= 2) func_001192E0(o, 2, &v);
        Str s(v);
        func_0036D590(self, func_000F98C0(s), &out);
        return lookup(out);
    }
    return lookup(func_00420340()->cur);
}
