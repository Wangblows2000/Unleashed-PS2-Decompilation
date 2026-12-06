#include "common.h"
extern "C" char D_007D31B0[];
extern "C" void boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct(void*, void*);
extern "C" void* func_0030FA80(void*, void*);
extern "C" void func_002CDA70(void*, void*);
extern "C" void func_002CA7B0(void*, int);
extern "C" void std_basic_streambuf_char_std_char_traits_char_Destruct(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_002CA6E0(void*, int);
extern "C" void func_002CA680(void*, int);
extern "C" void func_000F98C0(void*, void*);
extern "C" int Vec4_ToString(void* o, char** pp) {
    char buf[0x80];
    boost_io_basic_altstringbuf_char_std_char_traits_char_std_allocator_char_Destruct((buf), D_007D31B0);
    char* s = *pp;
    func_002CDA70((buf + 0x70), func_0030FA80(func_0030FA80(func_0030FA80(func_0030FA80((buf), s), s + 4), s + 8), s + 0xC));
    func_002CA7B0((buf + 0x5C), -1);
    std_basic_streambuf_char_std_char_traits_char_Destruct((buf + 0x38), -1);
    func_000D2760((buf + 0x28), -1);
    func_002CA6E0((buf) + 0xC, -1);
    func_002CA680((buf), -1);
    func_000F98C0(o, (buf + 0x70));
    func_000D2760((buf + 0x70), -1);
    return 0;
}
/* Vec4_ToString was func_00315A20 (address 0x00315A20); evidence: analysis/naming/names.csv */
