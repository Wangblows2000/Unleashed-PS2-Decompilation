#include "common.h"
struct V3 { f32 x, y, z; };
struct V4 { f32 x, y, z, w; };
struct Light { char b[0x30]; };
extern "C" void func_0051F640(Light* l, V4* col, V3* dir, f32 i);
extern "C" void func_0051F680(int n, Light* l, int e);
extern "C" void func_0051F3F0(int n, int e);
extern "C" void func_0051F3C0(f32 r, f32 g, f32 b);
extern "C" void func_005202F0();
extern "C" s32 D_0089C8F0[];
extern "C" s32 D_0089C920[];
extern "C" s32 PS2Skeleton_vfunc04() {
    V3 dir = { 0.0f, -1.0f, 0.0f };
    V4 col = { 1.0f, 1.0f, 1.0f, 1.0f };
    Light l;
    func_0051F640(&l, &col, &dir, 1.0f);
    func_0051F680(0, &l, 1);
    func_0051F3F0(0, 1);
    func_0051F3C0(1.0f, 1.0f, 1.0f);
    func_005202F0();
    D_0089C8F0[0] = 0;
    D_0089C920[0] = 1;
    return 1;
}
/* PS2Skeleton_vfunc04 was func_004FF350 (address 0x004FF350); evidence: analysis/naming/names.csv */
