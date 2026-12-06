// near miss: 54/63, p->last load scheduled after counter store, not before
#include "common.h"
struct S00500E10_8 { char pad[0xC]; s32 rate; };
struct S00500E10 {
    char pad0[0x8];
    S00500E10_8* info;
    u32 last;
    char pad1[0x32 - 0x10];
    u16 mode;
};
extern "C" u32* func_00501170(void);
extern "C" void func_006A6440(void);
extern "C" s32 D_00873BCC;
extern "C" void func_00500E10(S00500E10* p) {
    u32 step;
    switch (p->mode) {
    case 0x50:
    case 2:
        step = 60 / p->info->rate;
        break;
    case 3:
        step = 50 / p->info->rate;
        break;
    }
    u32 now = *func_00501170();
    D_00873BCC++;
    if (now >= p->last) {
        while (now - p->last < step || (u32)D_00873BCC > 0x96) {
            func_006A6440();
            D_00873BCC = 0;
            now = *func_00501170();
            if (now < p->last) break;
        }
    }
    p->last = now;
}
