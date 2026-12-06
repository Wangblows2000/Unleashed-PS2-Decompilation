#include "common.h"
extern "C" void func_00287FC0(void* o);
extern "C" f32 func_00287860(void* o);
extern "C" void func_00287810(void* o, f32 v);
extern "C" f32 func_00286FC0(void* o);
extern "C" void func_00286FB0(void* o, f32 v);
extern "C" void func_00284350(void* p);
struct S { char pad[0x14]; int mode; };
extern "C" void CSDLIB_CSceneMotionRepeat_vfunc02(S* s, char* o) {
    switch (s->mode) {
    case 0:
        func_00287FC0(o);
        break;
    case 1:
        func_00287810(o, func_00287860(o));
        break;
    case 2:
        func_00286FB0(o, -1.0f * func_00286FC0(o));
        break;
    case 3:
        func_00284350(*(void**)(o + 0xF0));
        break;
    }
}
/* CSDLIB_CSceneMotionRepeat_vfunc02 was func_00288BD0 (address 0x00288BD0); evidence: analysis/naming/names.csv */
