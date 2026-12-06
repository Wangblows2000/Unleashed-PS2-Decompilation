#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" char D_007FC320[];
extern "C" char D_007FC328[];
extern S509 D_00874500;
extern W19B D_00897DC0;
extern S509* D_00872C08;
extern s8 D_00872C04;
struct Inst { char pad[0x28]; int mode; };
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D0230(S509*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00462D20(void*);
extern "C" void func_00463230(void*);
extern "C" void func_00462F40(void*);
extern "C" void func_00463210(void*, int);
extern "C" void func_00463020(void*, int);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007FC320, D_007FC328, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
static inline Inst* get() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00897DC0);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return (Inst*)D_00872C08;
}
extern "C" void func_004629F0(char* t) {
    HeapStack_Push(1);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(*(char**)(t + 0x50) + 0x38);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    int m = get()->mode == 6;
    if (m) {
        func_00462D20(*(void**)(t + 0x50));
        func_00463230(*(void**)(t + 0x50));
        func_00462F40(*(void**)(t + 0x50));
    } else {
        func_00463210(*(void**)(t + 0x50), 1);
        func_00462D20(*(void**)(t + 0x50));
        func_00463230(*(void**)(t + 0x50));
        func_00462F40(*(void**)(t + 0x50));
    }
    func_00463020(*(void**)(t + 0x50), 1);
    HeapStack_Pop();
}
