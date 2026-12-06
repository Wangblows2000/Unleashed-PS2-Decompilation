#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
struct O8 { int a, b; };
extern "C" void func_00307EC0(void*);
extern "C" void func_00307F00();
extern "C" s8 D_00872D70;
extern "C" O8* D_00873314;
extern "C" O8 D_00872D74;
extern "C" char D_008915A0[];
static inline O8* inst() {
    if (D_00873314 == 0) {
        if (!D_00872D70) {
            func_00307EC0(&D_00872D74);
            func_00539F80(&D_00872D74, func_00307F00, D_008915A0);
            D_00872D70 = 1;
        }
        D_00873314 = &D_00872D74;
    }
    return D_00873314;
}
class CD_SquirrelObject { public: CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); int x0; u32 type; int x8; };
extern "C" void BasicString_AssignCStr(void*, const char*);
struct Str { char z[0xC]; Str& operator=(const char* s) { BasicString_AssignCStr(this, s); return *this; } };
struct Ent { Str a; Str b; Str c; };
extern "C" char D_007F5858[];
extern "C" char* func_000FD9C0(int, int);
extern "C" CD_SquirrelObject func_00307F60(O8*, int);
extern "C" CD_SquirrelObject func_001F5340(CD_SquirrelObject*, const char*);
extern "C" int SqObject_GetSize(CD_SquirrelObject*);
extern "C" CD_SquirrelObject SquirrelObject_GetValueInt(CD_SquirrelObject*, int);
extern "C" const char* func_001F51A0(const CD_SquirrelObject&, int);
extern "C" void BasicString_AssignCStr(void*, const char*);
extern "C" void* func_000D6BE0(unsigned int);
extern "C" void* func_00539830(void*, void*, void*, int, int);
extern "C" void func_003F4A40();
extern "C" void func_003F39B0();
extern "C" void func_00307FF0(O8*);
static inline bool isNil(CD_SquirrelObject* t, const char* k) { return func_001F5340(t, k).type == 0x01000001; }
struct S3F { char pad[0x104]; Ent* x104; int x108; };
extern "C" void func_003F4800(S3F* self, int a1) {
    O8* L = inst();
    CD_SquirrelObject t = func_00307F60(L, *(int*)(func_000FD9C0(a1, 0) + 0x14));
    bool nil = isNil(&t, D_007F5858);
    bool ok = !nil;
    if (ok) {
        CD_SquirrelObject arr = func_001F5340(&t, D_007F5858);
        self->x108 = SqObject_GetSize(&arr);
        int n = self->x108;
        self->x104 = (Ent*)func_00539830(func_000D6BE0(n * sizeof(Ent) + 0x10), (void*)func_003F4A40, (void*)func_003F39B0, 0x24, n);
        for (int i = 0; i < self->x108; i++) {
            self->x104[i].a = func_001F51A0(SquirrelObject_GetValueInt(&arr, i), 0);
            self->x104[i].b = func_001F51A0(SquirrelObject_GetValueInt(&arr, i), 1);
            self->x104[i].c = func_001F51A0(SquirrelObject_GetValueInt(&arr, i), 2);
        }
    }
    func_00307FF0(L);
}
