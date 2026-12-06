#include "common.h"
class CD_SquirrelObject { public: char pad[0x10]; ~CD_SquirrelObject(); };
struct E2F { s16 a, b, c, d; s32 x; };
struct T2F6750 { char pad0[0xC]; s32 n; E2F* p10; };
extern "C" char D_007D1880[];
extern "C" char D_007D14D8[];
extern "C" char D_007D1890[];
extern "C" char D_007D1898[];
extern "C" void func_002F6920(void*);
extern "C" s32 func_001F5230(void*, const char*);
extern "C" CD_SquirrelObject func_001F5340(void*, const char*);
extern "C" s32 SqObject_GetSize(const CD_SquirrelObject&);
extern "C" void* func_000D6BE0(u32);
extern "C" void func_002F6680(void*);
extern "C" E2F* func_00539830(void*, void*, void*, u32, u32);
extern "C" s16 func_002A46F0(void*, void*, const char*, s32, const char*, s32);
extern "C" char* func_002A5690(void*, void*, const char*, s32, const char*, const char*);
extern "C" char* func_006819D8(char*, const char*);
static inline void fill(T2F6750* s, s32 i, s16 a, const char* str) {
    char buf[0x40];
    func_006819D8(buf, str);
    E2F* e = &s->p10[i];
    e->a = a;
    e->b = buf[0] - 'A';
    e->c = (s16)(buf[2] - '0') + (s16)(buf[1] - '0') * 10;
    e->d = (s16)(buf[6] - '0') + (s16)(buf[5] - '0') * 10;
}
extern "C" void CNutsSeeThrough_vfunc00(T2F6750* s, void* o) {
    func_002F6920(s);
    const char* key = D_007D1880;
    if (func_001F5230(o, key)) {
        s->n = SqObject_GetSize(func_001F5340(o, key));
        s32 n = s->n;
        if (n > 0) {
            s->p10 = func_00539830(func_000D6BE0(n * 0xC + 0x10), (void*)func_002F6680, 0, 0xC, n);
            for (s32 i = 0; i < s->n; i++) {
                s16 a = func_002A46F0(s, o, key, i, D_007D14D8, -1);
                fill(s, i, a, func_002A5690(s, o, key, i, D_007D1890, D_007D1898));
            }
        }
    }
}
/* CNutsSeeThrough_vfunc00 was func_002F6750 (address 0x002F6750); evidence: analysis/naming/names.csv */
