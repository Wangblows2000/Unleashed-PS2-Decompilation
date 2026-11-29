#include "common.h"
class UnkVirt_00428DE0 {
public:
    char pad[0x1C];
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19(); virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24(); virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29(); virtual int v30();
};
struct V { f32 x, y, z; };
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_0087F7BC[];
extern "C" void func_0035C120(void* p);
extern "C" void func_00428DE0(UnkVirt_00428DE0* self, V* a, V* b) {
    if (D_0087F7B0[0] != 0x3C) return;
    if (D_0087F7BC[0] != 1) return;
    switch (*(s32*)((char*)self + 0x19C)) {
    case 7:
        if (b->y < a->y) {
            if (self->v30()) func_0035C120((char*)self + 0x230);
        }
        break;
    }
}
