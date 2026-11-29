#include "common.h"
struct S135In { char pad[0xF0]; void* fF0; };
struct S135Obj { char pad[0x108]; S135In* f108; };
extern "C" char D_007FBE90[];
extern "C" char D_007FBEA0[];
extern "C" char D_007FBEA8[];
extern "C" char D_007FBEB0[];
extern "C" char D_007FBEC0[];
extern "C" char D_007FBED0[];
extern "C" char D_007FBEE0[];
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB70(void*);
extern "C" void func_00218A70(void*, void*, char*, s32);
extern "C" void func_0045C280(S135Obj* self) {
    char* a[5] = {D_007FBEB0, D_007FBEC0, D_007FBEA0, D_007FBEA8, 0};
    char* b[3] = {D_007FBED0, D_007FBEE0, 0};
    s32 i;
    for (i = 0; a[i] != 0; i++) {
        func_00218A70(self->f108->fF0, D_007FBE90, a[i], 0);
    }
    for (i = 0; b[i] != 0; i++) {
        if (i & 1) {
            func_00218A70(self->f108->fF0, D_007FBE90, b[i], 1);
        } else {
            void* t = self->f108->fF0;
            func_00218A70(t, D_007FBE90, b[i], func_0047DB70(func_0047D8A0()) + 1);
        }
    }
    func_00218A70(self->f108->fF0, D_007FBE90, D_007FBEE0, 1);
}
