#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086CAC8 {
    u32 unk0[3];
    C_0086CAC8(const char* s) { func_001F9760(this, s); }
    virtual ~C_0086CAC8() {}
    virtual void unk_v1();
};
struct G { s32 unk0; };
struct O { u8 unk0[0x1C0]; char unk1C0[16]; };
extern G* D_00873270;
extern "C" void func_002C5000(G*, s32, void*, s32);
extern "C" s32 func_002C5D30(void*, const C_0086CAC8&, f32, s32, s32);
extern "C" s32 func_0099A920(O* s, void* a, s32 flag, s32 id) {
    if (flag) {
        if (id == -1) return -1;
        func_002C5000(D_00873270, id, a, -1);
        return -1;
    }
    return func_002C5D30(a, C_0086CAC8(s->unk1C0), 0.0f, 0, 0);
}
