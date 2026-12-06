#include "common.h"
extern "C" char D_00801D00[];
extern "C" char D_00801DC0[];
extern "C" char D_00801DB8[];
extern "C" char D_00801DE0[];
extern "C" void func_004A3370(void*, s32, s32);
extern "C" void BasicString_AssignCStr(void*, const char*);
extern "C" void func_00232C20(void*, const char*);
extern "C" void SquirrelObject_GetValueInt(void*, void*, s32);
extern "C" const char* func_001F5580(void*, const char*);
extern "C" void SquirrelObject_Destruct(void*, s32);
extern "C" void* func_004DEE60(const char*);
extern "C" void func_000FD460(void*, void*, s32, s32, s32);
struct T {
    char b[16];
    T(void* a, s32 n) { SquirrelObject_GetValueInt(this, a, n); }
    ~T() { SquirrelObject_Destruct(this, -1); }
};
struct Str { u32 w; u32 pad; char* p; };
static inline const char* cs(Str* s) { return (s->w & 1) ? s->p : (char*)s + 1; }
struct E { s32 used; s32 id; char obj[0x38]; };
struct O { char pad[0x24C]; char f24C[0xC]; s32 f258; s32 f25C; char pad2[0xC4]; E e[3]; Str name; };
extern "C" void func_004A3AC0(O* s) {
    s32 k = s->f25C % 3;
    if (s->e[k].used) func_004A3370(s, 1, k);
    s32 i = s->f25C + 1;
    s->f25C = i;
    for (; i < s->f25C + 3; i++) {
        if (i < s->f258) {
            s32 off = (i % 3) * 64;
            s32* p = (s32*)((s32)s + off + 0x324);
            if (*p == 0) {
                BasicString_AssignCStr(&s->name, D_00801D00);
                func_00232C20(&s->name, D_00801DC0);
                {
                    T t(s->f24C, i);
                    func_00232C20(&s->name, func_001F5580(&t, D_00801DB8));
                }
                func_00232C20(&s->name, D_00801DE0);
                void* r = func_004DEE60(cs(&s->name));
                if (*p == 0) {
                    *(s32*)((char*)s + off + 0x328) = i;
                    func_000FD460((char*)s + off + 0x32C, r, 0xB, 0, 0);
                    *p = 1;
                }
            }
        }
    }
}
