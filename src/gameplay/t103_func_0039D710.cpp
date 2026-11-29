#include "common.h"
struct Str { u32 flag; u32 pad; char* p; u32 pad2; };
extern "C" char D_007EFA50[], D_007EFA60[], D_007EFA70[];
extern "C" char D_007EFAD0[], D_007EFAC0[], D_007EFAE0[], D_007EFAF0[], D_007EFB00[], D_007EFB10[], D_007EFB20[], D_007EFB30[], D_007EFB40[];
extern "C" void func_0039D4D0(char* self);
extern "C" void func_0039D5F0(char* self);
extern "C" void func_0039D200(Str* r, char* self, u32 i);
extern "C" void func_0039D0A0(Str* r, char* self, u32 i);
extern "C" void func_002178B0(void* o, const char* s);
extern "C" void func_00218350(void* o, const char* s, s32 f);
extern "C" void func_000D2760(void*, s32);
#define CS(s) (((s).flag & 1) ? (const char*)(s).p : (const char*)((char*)&(s) + 1))
extern "C" void func_0039D710(char* self) {
    func_0039D4D0(self);
    func_0039D5F0(self);
    for (u32 i = 0; i < 3; i++) {
        Str s;
        func_0039D200(&s, self, i);
        func_002178B0(self + 0x7F4, CS(s));
        func_00218350(self + 0x7F4, CS(s), 0);
        func_000D2760(&s, -1);
    }
    func_002178B0(self + 0x7F4, D_007EFA50);
    func_002178B0(self + 0x7F4, D_007EFA60);
    func_002178B0(self + 0x7F4, D_007EFA70);
    for (u32 i = 0; i < 4; i++) {
        Str s;
        func_0039D0A0(&s, self, i);
        func_002178B0(self + 0x83C, CS(s));
        func_000D2760(&s, -1);
    }
    func_002178B0(self + 0x83C, D_007EFAD0);
    func_002178B0(self + 0x83C, D_007EFAC0);
    func_002178B0(self + 0x83C, D_007EFAE0);
    func_002178B0(self + 0x83C, D_007EFAF0);
    func_002178B0(self + 0x83C, D_007EFB00);
    func_002178B0(self + 0x83C, D_007EFB10);
    func_002178B0(self + 0x83C, D_007EFB20);
    func_002178B0(self + 0x83C, D_007EFB30);
    func_002178B0(self + 0x83C, D_007EFB40);
}
