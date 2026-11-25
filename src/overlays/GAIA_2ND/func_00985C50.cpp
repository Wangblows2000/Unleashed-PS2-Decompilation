#include "common.h"
struct E { u32 id; u8 flag; u8 pad[11]; };
extern "C" E D_0099D200[];
extern "C" void func_002C5D30(u32 id, s32 a, s32 b, s32 c, f32 d);
extern "C" void func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_00985C50(void* s, s32 i, s32 a) {
    s32 k = 0;
    if (i == 12) k = 1;
    u32 id = D_0099D200[i].id;
    if (D_0099D200[i].flag) func_002C5D30(id, a, k, 0, 500.0f);
    else func_002C5C30(id, k, 0, 0);
}
