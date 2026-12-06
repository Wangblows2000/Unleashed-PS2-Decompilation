#include "common.h"
// Re-initialises a playback slot (TENTATIVE): binds data d, optionally builds a controller in self->store, rebuilds the cursor.
inline void* operator new(unsigned int, void* p) { return p; }
class UnkVirt_00288120 { public: virtual void v0(); virtual void v1(void* d); };
extern "C" u8 D_00851F40[];
extern "C" u8 D_00851F30[];
extern "C" u8 D_0084A130[];
extern "C" void CsdmScene_ResetState(void* self);
extern "C" void func_00286560(void* p, int v);
extern "C" void CsdmRCPtr_Assign(void* p, long v);
extern "C" void func_002865A0(void* p, int v);
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
class CC_CSDLIB_CMotionPalette { public: virtual ~CC_CSDLIB_CMotionPalette(); CC_CSDLIB_CMotionPalette(void* d, int k); };
struct T102C { void* vt; char m[8]; int c; };
struct T102D { char pad[4]; f32 f4; char pad2[4]; f32 fC; f32 f10; };
struct T102S {
    char pad[4]; char sub[8]; T102D* data; char pad2[0x88 - 0x10]; T102C* ctl; CC_CSDLIB_CMotionPalette* cur;
    f32 f90; f32 f94; char pad3[4]; f32 f9C; f32 fA0; char pad4[0xD0 - 0xA4]; f32 fD0; char pad5[0xE4 - 0xD4];
    void* vE4; char pad6[0xF0 - 0xE8]; void* vF0; char* store;
};
extern "C" void func_00288120(T102S* self, T102D* d, long a2, void* a3, void* a4, void* a5) {
    CsdmScene_ResetState(self);
    func_00286560(self->sub, 0);
    self->data = 0;
    CsdmRCPtr_Assign(self->sub, a2);
    self->data = d;
    self->vE4 = a3;
    if (a5) {
        T102C* p = (T102C*)self->store;
        if (p) {
            char* in = p->m;
            p->vt = D_00851F40;
            CSDLIB_RCPtrAbs_Construct(in);
            *(void**)in = D_0084A130;
            func_002865A0(in, 0);
            func_00286560(in, 0);
            p->c = 0;
            p->vt = D_00851F30;
            ((UnkVirt_00288120*)p)->v1(a5);
        }
        self->ctl = p;
    }
    if (self->cur) {
        self->cur->~CC_CSDLIB_CMotionPalette();
        self->cur = 0;
    }
    if (self->data) {
        if (self->ctl) self->cur = new (self->store + 0x10) CC_CSDLIB_CMotionPalette(self->data, self->ctl->c);
        else self->cur = new (self->store + 0x10) CC_CSDLIB_CMotionPalette(self->data, 0);
    }
    self->f9C = self->data->fC;
    self->fA0 = self->data->f10;
    f32 t = self->f9C;
    self->f90 = t;
    self->f94 = t;
    self->fD0 = d->f4 + 1.0f;
    self->vF0 = a4;
}
