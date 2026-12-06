#include "common.h"
class UnkVirt_00286FD0 { public: virtual void d(s32 f); };
struct S25Y { s32 c; };
extern "C" void* CSDLIB_CMotionPalette_Construct(void* a, void* b, void* c);
struct S25W { char pad0[0xC]; void* w0c; char pad1[0x78]; S25Y* w88; UnkVirt_00286FD0* w8c; char pad2[0x64]; char* wf4; };
extern "C" void func_00286FD0(S25W* t) {
    if (t->w8c) {
        t->w8c->d(-1);
        t->w8c = 0;
    }
    if (t->w0c) {
        if (t->w88) {
            void* p = t->wf4 + 0x10;
            if (p) p = CSDLIB_CMotionPalette_Construct(p, t->w0c, *(void**)((char*)t->w88 + 0xC));
            t->w8c = (UnkVirt_00286FD0*)p;
        } else {
            void* p = t->wf4 + 0x10;
            if (p) p = CSDLIB_CMotionPalette_Construct(p, t->w0c, 0);
            t->w8c = (UnkVirt_00286FD0*)p;
        }
    }
}
