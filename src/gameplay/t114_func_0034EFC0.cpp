#include "common.h"
extern "C" void func_000D2760(void*, s32);
struct Buf {
    u32 v[3];
    Buf() {
        u32* p = v;
        for (u32 i = 0; i < 3; i++) p[i] = 0;
    }
    ~Buf() { func_000D2760(this, -1); }
};
struct It {
    u32* p;
    It(u32* x) : p(x) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
};
struct WStr {
    union {
        u32 w0;
        struct { u8 l : 1; u8 sz : 7; } s;
    };
    u32 w4;
    u32* w8;
    bool isLong() const { return w0 & 1; }
    u32 size() const { return isLong() ? w4 : s.sz; }
    u32* data() { return isLong() ? w8 : (u32*)&w4; }
    It begin() { return It(data()); }
    It end() {
        u32* d;
        u32 n;
        if (!(w0 & 1)) {
            n = s.sz;
            d = (u32*)&w4;
        } else {
            d = w8;
            n = w4;
        }
        return It(d + n);
    }
};
extern "C" {
extern u32 D_007D9930[];
extern u32 D_007E92F4[];
extern u16 D_007D5A00[];
void BasicString_Reserve(Buf*, u32);
void func_00312420(Buf*, s8);
void func_000F98C0(void*, Buf*);
}
inline u32* findc(u32* first, u32* last, u16 c) {
    while (first != last && (u16)*first != c) ++first;
    return first;
}
extern "C" s32 func_0034EFC0(void* self, WStr* in) {
    Buf b;
    BasicString_Reserve(&b, in->size() << 1);
    for (It it = in->begin(); it != in->end(); it.p++) {
        u16 c = *(u16*)it.p;
        u32* e = findc(D_007D9930, D_007E92F4, c);
        if (e == D_007E92F4) {
            if (c < 0x80) {
                func_00312420(&b, (s8)c);
            } else {
                func_00312420(&b, (s8)0x81);
                func_00312420(&b, 0x40);
            }
        } else {
            u16 sj = D_007D5A00[e - D_007D9930];
            if (sj < 0x80) {
                func_00312420(&b, (s8)(sj & 0x7F));
            } else {
                func_00312420(&b, (s8)((sj >> 8) & 0xFF));
                func_00312420(&b, (s8)(sj & 0xFF));
            }
        }
    }
    func_000F98C0(self, &b);
    return 0;
}
