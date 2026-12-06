#include "common.h"
extern "C" char D_007D2E20[];
extern "C" void boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(void* a, const char* s);
extern "C" void* func_0030FA80(void* a, void* p);
extern "C" void func_002CDA70(void* res, void* a);
extern "C" void func_002CA7B0(void* p, s32 f);
extern "C" void std_basic_streambuf_char_std_char_traits_char_Destruct(void* p, s32 f);
extern "C" void func_000D2760(void* p, s32 f);
extern "C" void func_002CA6E0(void* p, s32 f);
extern "C" void func_002CA680(void* p, s32 f);
extern "C" void func_000F98C0(void* self, void* res);
extern "C" s32 Matrix44_ToString(void* self, char** src) {
    char res[16];
    char a[0x70];
    boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(a, D_007D2E20);
    char* s = *src;
    void* r = func_0030FA80(a, s);
    r = func_0030FA80(r, s + 0x10);
    r = func_0030FA80(r, s + 0x20);
    r = func_0030FA80(r, s + 0x30);
    r = func_0030FA80(r, s + 0x4);
    r = func_0030FA80(r, s + 0x14);
    r = func_0030FA80(r, s + 0x24);
    r = func_0030FA80(r, s + 0x34);
    r = func_0030FA80(r, s + 0x8);
    r = func_0030FA80(r, s + 0x18);
    r = func_0030FA80(r, s + 0x28);
    r = func_0030FA80(r, s + 0x38);
    r = func_0030FA80(r, s + 0xC);
    r = func_0030FA80(r, s + 0x1C);
    r = func_0030FA80(r, s + 0x2C);
    r = func_0030FA80(r, s + 0x3C);
    func_002CDA70(res, r);
    func_002CA7B0(a + 0x5C, -1);
    std_basic_streambuf_char_std_char_traits_char_Destruct(a + 0x38, -1);
    func_000D2760(a + 0x28, -1);
    func_002CA6E0(a + 0xC, -1);
    func_002CA680(a, -1);
    func_000F98C0(self, res);
    func_000D2760(res, -1);
    return 0;
}
/* Matrix44_ToString was func_0030E550 (address 0x0030E550); evidence: analysis/naming/names.csv */
