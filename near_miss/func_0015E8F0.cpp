// near miss: 67/74 with mwcps2-3.0b38-030307, only list-null test bnez vs bnel differs
#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
inline void* operator new(unsigned int, void* p) { return p; }
struct Tag0015E8F0 {};
extern "C" void func_0015FF40(void* self, const Tag0015E8F0* a, const Tag0015E8F0* b);
extern "C" void func_00160290(void* self, const Tag0015E8F0* a, const Tag0015E8F0* b);
struct M14_0015E8F0 { u8 b[0x10]; };
struct M24_0015E8F0 { u8 b[0x10]; };
struct E0015E8F0 {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
    M14_0015E8F0 m14;
    M24_0015E8F0 m24;
    s32 i34;
    s32 i38;
    s32 i3C;
    u8 b40;
    f32 f44;
    u8 b48;
    f32 f4C;
    void Init(s32 i, u8 b, f32 f) {
        a0 = -1; a4 = -1; a8 = 0; aC = -1; a10 = 0;
        { Tag0015E8F0 x, y; func_0015FF40(&m14, &x, &y); }
        { Tag0015E8F0 x, y; func_00160290(&m24, &x, &y); }
        i34 = i; i38 = -1; i3C = -1; b40 = 1; f44 = f; b48 = b; f4C = f;
    }
};
struct S0015E8F0 {
    u8 pad[0x1E8];
    E0015E8F0** list;
    u32 count;
    u8 pad1F0[0x25C - 0x1F0];
    u8 b25C;
    f32 f260;
};
extern "C" s32 Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_0015EA20(S0015E8F0* s);
extern "C" void func_0039C850(S0015E8F0* s, u32 n, S0015E8F0* o, s32 z);
extern "C" void func_0015E8F0(S0015E8F0* s, u32 n) {
    func_0015EA20(s);
    if (!s->list) {
        s->list = (E0015E8F0**)Heap_Alloc(n * 4, 0, 0, 0);
        for (u32 i = 0; i < n; i++) {
            E0015E8F0* e;
            if ((e = (E0015E8F0*)func_000D6BD0(0x50)) != 0) {
                e->Init(i, s->b25C, s->f260);
            }
            s->list[i] = e;
        }
        s->count = n;
    }
    func_0039C850(s, n, s, 0);
}
