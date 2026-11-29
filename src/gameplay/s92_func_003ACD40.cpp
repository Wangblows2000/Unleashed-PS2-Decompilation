#include "common.h"
struct Buf { char b[0x30]; };
struct Obj { char pad[0xA45]; u8 f45; char pad2[0xBFC - 0xA46]; u8 f; };
extern "C" char* D_00872CE8;
extern "C" char D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
extern "C" void func_000FE1A0(Buf* b, char* s);
extern "C" s32 func_000FD610(Buf* b);
extern "C" s32 func_000FD720(Buf* b);
extern "C" void func_000FD0C0(Buf* b, int n);
extern "C" s32 func_0010D330(char* p);
extern "C" void func_003ACE20(Obj* o);
extern "C" void func_003ACFA0(Obj* o);
extern "C" void func_003ACD40(Obj* o) {
    if (o->f != 0) return;
    char* g = D_00872CE8;
    if (!g) return;
    Buf buf;
    func_000FE1A0(&buf, g + 0xCC);
    if (!func_000FD610(&buf) || !func_000FD720(&buf)) {
        func_000FD0C0(&buf, -1);
        return;
    }
    if (func_0010D330(D_0087F7B0)) {
        func_003ACE20(o);
        func_003ACFA0(o);
    } else if (D_0087F7C4[0] == 0) {
        func_003ACE20(o);
    } else {
        func_003ACFA0(o);
    }
    o->f = 1;
    o->f45 = 1;
    func_000FD0C0(&buf, -1);
}
