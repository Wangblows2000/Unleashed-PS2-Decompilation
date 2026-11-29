#include "common.h"
class CO_000DCC90_000D2760 {
public:
    char pad[0xC];
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct G { char pad[0x369C]; s32 cur; char pad2[0x3C94 - 0x36A0]; s32 tab[7]; };

extern "C" s32 D_0076053C[];
extern "C" s32 D_00760540[];
extern "C" char D_007EBD70[];
extern "C" G* func_00420340(void);
extern "C" s32 func_00119AD0(void* o);
extern "C" void func_001192E0(void* o, s32 i, const char** out);
extern "C" Str func_000F98C0(const Str& s);
extern "C" void func_0036D590(void* self, const Str& s, s32* out);
extern "C" s32 func_00100740(const Str& s, const char* t);
inline void setv(s32 i, s32 v) {
    if (i < 0 || i > 6) return;
    if (v < D_0076053C[0] || v > D_00760540[0]) return;
    func_00420340()->tab[i] = v;
}
extern "C" s32 func_0036EA50(void* self, void* o) {
    s32 n = func_00119AD0(o);
    if (n == 3) {
        s32 out;
        const char* v = 0;
        if (n >= 2) func_001192E0(o, 2, &v);
        Str s(v);
        const char* w = 0;
        if (n >= 3) func_001192E0(o, 3, &w);
        Str t(w);
        func_0036D590(self, func_000F98C0(s), &out);
        if (!func_00100740(t, D_007EBD70)) setv(out, 1);
        else setv(out, 0);
        return 0;
    }
    setv(func_00420340()->cur, 0);
    return 0;
}
