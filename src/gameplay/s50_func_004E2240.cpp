#include "common.h"
class UnkVirt_004E2240 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v28a(); virtual void v28b();
    virtual f32 v29(); virtual f32 v30();
    char pad2[0x350]; s32 a370; s32 a374;
};
extern "C" s32 func_00473340(void);
extern "C" s32 func_004E2240(UnkVirt_004E2240* self) {
    if (self->a370 != 0) {
        if (self->a374 != 0) {
            f32 a = self->v29();
            f32 b = self->v30() - 1.0f;
            s32 r = 1;
            if (a < b) r = 0;
            return (u8)r;
        }
        return 0;
    }
    return func_00473340();
}
