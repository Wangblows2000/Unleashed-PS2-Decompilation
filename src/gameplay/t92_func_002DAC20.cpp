#include "common.h"
extern "C" s32 D_0087F7C4[];
extern "C" s32 D_0087F7BC[];
extern "C" char D_007CF5A8[];
extern "C" char D_007CF5B0[];
extern "C" s32 func_0067EA78(const void* a, const void* b, u32 n);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class CC_CVector_45 {
public:
    char pad0[0x10];
    CVector a;
    CVector b;
    char pad30[0xF0 - 0x30];
    CC_CVector_45();
};
struct Entry { char pad[0x60]; };
struct Hdr {
    char magic[4];
    u32 ver;
    s32 count;
    char pad0C[4];
    char tag[0x10];
    Entry e[1];
};
struct Vec { u32 cap; u32 size; CC_CVector_45* data; };
extern "C" void func_002DBBF0(CC_CVector_45* o, s32 id, Entry* e);
extern "C" void func_002DBD30(Vec* v, CC_CVector_45* pos, u32 n, CC_CVector_45* val);
struct Self { char pad0[0xC]; s32 fC; char pad10[4]; Vec v; };
extern "C" s32 func_002DAC20(Self* self, s32 id, Hdr* h) {
    if (!h) return 0;
    if (D_0087F7C4[0] != 1 || id == D_0087F7BC[0]) {
        if (func_0067EA78(h, D_007CF5A8, 4)) return 0;
        if (h->ver != 0x20071208) return 0;
        if (func_0067EA78(h->tag, D_007CF5B0, 3)) return 0;
        Entry* e = h->e;
        for (s32 i = 0; i < h->count; i++, e++) {
            CC_CVector_45 o;
            func_002DBBF0(&o, id, e);
            func_002DBD30(&self->v, self->v.data + self->v.size, 1, &o);
            self->fC++;
        }
        return 1;
    }
}
