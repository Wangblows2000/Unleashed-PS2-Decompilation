#include "common.h"
struct G { char pad[0xC]; s32 c; };
extern G* D_0077F760[];
extern char D_007F9A40[];
extern char D_007B0730[];
extern "C" void func_0067D008(s32 a, const char* s);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
struct Tag { Tag() {} };
struct Z;
extern "C" void VectorU32_ConstructRange(Z* z, s32* b, s32* e, Tag t);
struct Z {
    u32 cap; u32 size; s32* data;
    Z(const Z& o) : cap(0), size(0), data(0) { VectorU32_ConstructRange(this, o.data, o.data + o.size, Tag()); }
};
struct E { f32 f; Z b; };
inline void* operator new(unsigned int, void* p) { return p; }
struct V { u32 cap; u32 size; E* data; };
extern "C" void func_00432690(V* v, const E* first, const E* last) {
    s32 n = last - first;
    if (v->size > 0xFFFFFFF) {
        func_0067D008(D_0077F760[0]->c, D_007F9A40);
        func_0067B560();
    }
    if (n != 0) {
        E*& d = v->data;
        E* p = (E*)func_000D6BD0(n * sizeof(E));
        if (!p) {
            func_0067D008(D_0077F760[0]->c, D_007B0730);
            func_0067B560();
        }
        d = p;
        v->cap = n;
        for (E* it = v->data; first != last; ++it, ++first) {
            new (it) E(*first);
            v->size++;
        }
    }
}
