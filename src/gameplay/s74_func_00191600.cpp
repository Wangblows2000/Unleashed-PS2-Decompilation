#include "common.h"
struct E { int a, b, c; u8 d; };
class Cc { public: virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19(); virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24(); virtual int v25(); virtual int v26(); virtual int v27(); char pad[0x37C - 4]; int f37C; char pad2[0x6D0 - 0x380]; E* p6D0; };
extern "C" int func_001788D0(int, int);
extern "C" int func_0038A850();
extern "C" int func_0038A820(int);
extern "C" int func_002C5C30(int, int, int, int);
extern int D_00875C40[];
extern u8 D_00870C40[8];
extern int D_0075B120[];
extern "C" void func_00191600(Cc* self, int idx) {
    int s2 = self->v27();
    if (func_001788D0(self->f37C, 0x1E)) s2 = 4;
    if (s2 == 10) return;
    int s1 = ((int*)((char*)D_0075B120 + s2 * 24))[idx];
    if (s1) {
        self->p6D0[idx].a = idx;
        self->p6D0[idx].b = s2;
        if (!func_0038A850()) {
            if (func_0038A820(0)) self->p6D0[idx].c = func_002C5C30(s1, 0x10, 1, 0);
            else self->p6D0[idx].c = func_002C5C30(s1, 0, 0, 0);
            self->p6D0[idx].d = D_00870C40[idx];
        }
    }
}
