#include "common.h"
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p, int f);
extern "C" int func_0010A090(void* p, int k);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" char D_0087C7C0[];
extern "C" char D_00886800[];
extern "C" s8 D_00872D50;
extern "C" void* D_00872D88;
struct S { char pad[0x140]; int f140; int f144; int p148[2]; int f150; int f154; };
extern "C" int func_0031F090(S* s) {
    if (D_00872D88 == 0) {
        if (D_00872D50 == 0) {
            CMessageManager_Construct(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)CMessageManager_Destruct, D_00886800);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    if (func_0010A090(D_00872D88, s->f154) == 0 || s->f144 == 1) {
        s->f150 = 0;
        s->f154 = 0;
        s->f140 = 0;
        return 0;
    }
    return 1;
}
