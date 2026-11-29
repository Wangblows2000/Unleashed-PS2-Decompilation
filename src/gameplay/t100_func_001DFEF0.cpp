#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_001DFEF0 {
public:
    long use;
    long weak;
    virtual ~UnkVirt_001DFEF0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_001DFEF0* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
extern "C" char D_007BDD00[];
extern "C" C_0084A2C0 func_001E0990(void* self);
extern "C" void func_001E80D0(void* self);
extern "C" void func_001E74D0(void* self);
extern "C" s32 func_001DDBD0(void* self, void* a, C_0084A2C0* b, void* c, void* d);
extern "C" s32 func_001E8220(void* self);
extern "C" SP func_001E95D0(void* m, const s32& k);
extern "C" s32 func_001E81E0(void* self);
extern "C" bool func_0016E8B0(void* self, char* s, s32 n, s32 v, SP p);
extern "C" void func_001DFEF0(char* self) {
    C_0084A2C0 t = func_001E0990(self);
    func_001E80D0(self);
    func_001E74D0(self);
    if (func_001DDBD0(self, self + 0xEC0, &t, self + 0xD90, self + 0xF40)) {
        bool ok;
        {
            s32 k = func_001E8220(self);
            SP p = func_001E95D0(self + 0xED0, k);
            ok = func_0016E8B0(self, D_007BDD00, 0x1377, func_001E81E0(self), p);
        }
        if (!ok) func_001E80D0(self);
        *(f32*)(self + 0xED4) -= 0.3f;
    }
}
