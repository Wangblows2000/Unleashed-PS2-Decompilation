#include "common.h"
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M { char b[0x40]; M(const M& o) { func_001FA490(this, &o); } } __attribute__((aligned(16)));
struct TE { s32 a0, a4, a8, aC, a10, a14, a18, a1C; };
struct G { char pad[0x18]; char* p18; };
struct S {
    char pad[0x28]; u8 b28; char p29[6]; u8 b2F; u8 b30; char p31[0x40 - 0x31]; s32 n40; char p44[0x50 - 0x44];
    s32 n50; char p54[0x5C - 0x54]; s32 n5C; s32 n60; char* p64; void* p68; char p6C[0x74 - 0x6C];
    char m74[0x2C]; char mA0[0x2C]; char mCC[0x2C]; char mF8[0x78]; char m170[4];
};
extern "C" TE D_007A9CF0[];
extern "C" s32 D_007A9DC0[];
extern "C" s32 D_007A9DC4[];
extern "C" char D_0075A1F0[];
extern "C" char D_0075A200[];
extern "C" char D_0075A210[];
extern "C" M D_007C2DE0;
extern "C" G* D_00872CE8;
extern "C" void func_000D2990(void* a, void* b, s32 c, void* d, s32 e);
extern "C" void func_001152B0(S* s);
extern "C" f32 func_002F60D0(void* a, void* b);
extern "C" void func_000DAB40(void* a, f32 f);
extern "C" void func_00114DE0(void* a, void* b, s32 c, M* m);
extern "C" void CStageChip_vfunc02(S* s) {
    TE* e = &D_007A9CF0[s->n50];
    func_000D2990(s->m74, s, e->a0, D_0075A1F0, e->a4);
    e = &D_007A9CF0[s->n50];
    func_000D2990(s->mA0, s, e->a10, D_0075A200, e->a14);
    func_000D2990(s->mCC, s, D_007A9DC0[0], D_0075A210, D_007A9DC4[0] + 1);
    char* g = D_00872CE8->p18;
    if (s->b30 == 1) func_001152B0(s);
    func_000DAB40(s->mF8, func_002F60D0(g + 0x2DC, s->m170));
    if (s->n40 >= 0) s->b28 = 1;
    e = &D_007A9CF0[s->n50];
    s->b2F = e->aC;
    if (s->n60 > 0) {
        M m(D_007C2DE0);
        char* p = s->p64;
        for (s32 i = 0; i < s->n60; i++, p += 0x40) {
            func_00114DE0(p, s->p68, s->n5C, &m);
        }
    }
}
/* CStageChip_vfunc02 was func_00112A80 (address 0x00112A80); evidence: analysis/naming/names.csv */
