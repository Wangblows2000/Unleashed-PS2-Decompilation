#include "common.h"
extern "C" void boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(void*, void*);
extern "C" void* func_0030FA80(void*, int*);
extern "C" void func_002CDA70(void*, void*);
extern "C" void func_002CA7B0(void*, int);
extern "C" void std_basic_streambuf_char_std_char_traits_char_Destruct(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_002CA6E0(void*, int);
extern "C" void func_002CA680(void*, int);
extern "C" void func_000F98C0(void*, void*);
extern "C" char D_007D34A0[];
extern "C" int Vec3_ToString(void* self, int* p) {
    char t[0x10];
    char o[0x70];
    boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(o, D_007D34A0);
    int* q = (int*)p[1];
    void* r = func_0030FA80(o, q);
    r = func_0030FA80(r, q + 1);
    r = func_0030FA80(r, q + 2);
    func_002CDA70(t, r);
    func_002CA7B0(o + 0x5C, -1);
    std_basic_streambuf_char_std_char_traits_char_Destruct(o + 0x38, -1);
    func_000D2760(o + 0x28, -1);
    func_002CA6E0(o + 0xC, -1);
    func_002CA680(o, -1);
    func_000F98C0(self, t);
    func_000D2760(t, -1);
    return 0;
}
/* Vec3_ToString was func_0031AAD0 (address 0x0031AAD0); evidence: analysis/naming/names.csv */
