#include "common.h"
struct Info { s32 x0; s16* par; char p8[8]; s32 n; };
struct Self { Info* info; char x4[0xC]; char x10[0xC]; s8* flags; char p20[8]; u8 x28; };
extern "C" s32 func_0025EB40(Self* s, s32 i, s32 n);
extern "C" void* func_0025E5F0(void* c, s32 i);
extern "C" void func_0025E580(void* a, void* b);
extern "C" void* func_0025EAF0(Self* s, s32 p);
extern "C" void func_0025E800(void* a, void* b, void* c);
extern "C" void func_0025E7D0(Self* s, s32 i, s32 n);
extern "C" void func_0025E610(Self* s, s32 idx) {
    s32 i = idx + 1;
    s32 n = s->info->n;
    s->flags[idx] |= 4;
    for (; i < n; i++) {
        if (s->flags[s->info->par[i]] & 4) {
            if (!func_0025EB40(s, i, 1)) {
                func_0025E5F0(s->x4, i);
            } else {
                void* a = func_0025E5F0(s->x10, i);
                if (s->info->par[i] != -1) {
                    void* b = func_0025EAF0(s, s->info->par[i]);
                    func_0025E800(func_0025E5F0(s->x4, i), b, a);
                } else {
                    func_0025E580(func_0025E5F0(s->x4, i), a);
                }
                func_0025E7D0(s, i, 1);
                func_0025E5F0(s->x4, i);
            }
            s->flags[i] |= 4;
            s->x28 = 0;
        }
    }
    for (i = idx + 1; i < n; i++) {
        s8 f = s->flags[i];
        if (f & 4) {
            s->flags[i] = f | 2;
            s->flags[i] &= ~4;
        }
    }
}
