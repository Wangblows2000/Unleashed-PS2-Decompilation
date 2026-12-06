/*
 * func_003A9540 -- SLUS_218.46, 0x003A9540, 1156 bytes. Names are placeholders.
 * State-dependent dispatcher: tests the object at 0x0087F7B0 with func_0010D330/func_0010D300/func_0010D340,
 * forwards entries of x (func_000FDA10(x, i)) to helpers of self->p50, and lazily creates the 0xD0-byte
 * objects at p50+0x264 and p50+0x31C (constructor func_003457F0). TENTATIVE: all field meanings.
 */
#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) {
    return func_000D6BD0(n);
}
class CC_003457F0 {
public:
    char pad[0xD0];
    CC_003457F0(void* owner);
};
struct S12nEnt003A9540 {
    u8 pad0[0x18];
    s32 w18;
};
struct S12nArg003A9540 {
    u8 pad0[0x1C];
    s32 w1C;
};
struct S12nP003A9540 {
    u8 pad0[0xC];
    void* wC;
    u8 pad10[0x264 - 0x10];
    CC_003457F0* w264;
    u8 pad268[0x31C - 0x268];
    CC_003457F0* w31C;
};
struct S12nSelf003A9540 {
    u8 pad0[0x50];
    S12nP003A9540* p50;
};
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
extern "C" u8 D_00871C38;
extern "C" u8 D_00871C3C;
extern "C" u8 D_00871C40;
extern "C" u8 D_00871C44;
extern "C" u8 D_00873468;
extern "C" char D_007F0828[];
extern "C" char D_007F0838[];
extern "C" char D_007F0848[];
extern "C" s32 func_0010D330(void* s);
extern "C" s32 func_0010D300(void* s);
extern "C" s32 func_0010D340(void* s);
extern "C" S12nEnt003A9540* func_000FDA10(S12nArg003A9540* x, s32 i);
extern "C" void StageStartUi_LoadProject(S12nP003A9540* p, void* e);
extern "C" void Hud_LoadSonicCountdownScenes(S12nP003A9540* p, void* e);
extern "C" void func_00444F40(S12nP003A9540* p, void* e);
extern "C" void func_004450E0(S12nP003A9540* p, void* e);
extern "C" s32 func_003ADD20(S12nP003A9540* p);
extern "C" void LoadNcpFilesFromArchive(void* a, void* e);
extern "C" void* func_00222FE0(void* a, char* s);
extern "C" void func_00216E00(void* a, void* b);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_00218350(void* a, char* s, s32 c);
extern "C" void func_00345A40(CC_003457F0* o, void* e);
extern "C" void func_0033F5A0(CC_003457F0* o);

extern "C" void func_003A9540(S12nSelf003A9540* self, S12nArg003A9540* x) {
    if (func_0010D330(D_0087F7B0)) {
        StageStartUi_LoadProject(self->p50, x);
    } else if (func_0010D300(D_0087F7B0)) {
        if (D_0087F7B0[0] == 0x2E) {
            if (D_00871C3C) {
                S12nEnt003A9540* e = func_000FDA10(x, 0);
                S12nP003A9540* p = self->p50;
                if (e->w18 >= 0x20) {
                    LoadNcpFilesFromArchive(p->wC, e);
                    void* s = D_00873468 ? (u8*)p + 0x80C : (u8*)p + 0x824;
                    func_00216E00(s, func_00222FE0(p->wC, D_007F0828));
                    func_00216F00(s);
                    func_00217140(s);
                    func_00217220(s);
                    func_00218350(s, D_007F0838, 0);
                }
            }
            if (D_00871C40) {
                S12nEnt003A9540* e = func_000FDA10(x, 1);
                S12nP003A9540* p = self->p50;
                if (e->w18 >= 0x20) {
                    LoadNcpFilesFromArchive(p->wC, e);
                    void* s = D_00871C38 ? (u8*)p + 0x80C : (u8*)p + 0x824;
                    func_00216E00(s, func_00222FE0(p->wC, D_007F0848));
                    func_00216F00(s);
                    func_00217140(s);
                    func_00217220(s);
                    func_00218350(s, D_007F0848, 0);
                }
            }
            if (D_00871C44) {
                if (self->p50->w264 == 0) {
                    self->p50->w264 = new CC_003457F0(self);
                }
                func_00345A40(self->p50->w264, func_000FDA10(x, 2));
                func_0033F5A0(self->p50->w264);
            }
        } else {
            StageStartUi_LoadProject(self->p50, func_000FDA10(x, 2));
        }
    } else if (func_0010D340(D_0087F7B0)) {
        StageStartUi_LoadProject(self->p50, func_000FDA10(x, 1));
        if (D_0087F7C4[0] == 0) {
            Hud_LoadSonicCountdownScenes(self->p50, func_000FDA10(x, 0));
        }
    } else {
        StageStartUi_LoadProject(self->p50, func_000FDA10(x, 0));
        if (D_0087F7C4[0] == 0) {
            func_00444F40(self->p50, func_000FDA10(x, 3));
            if (func_003ADD20(self->p50)) {
                func_004450E0(self->p50, func_000FDA10(x, 5));
            }
        } else {
            if (func_003ADD20(self->p50)) {
                func_004450E0(self->p50, func_000FDA10(x, 4));
            }
        }
    }

    if (func_0010D330(D_0087F7B0)) {
        return;
    }
    if (func_0010D300(D_0087F7B0)) {
        return;
    }
    if (!func_0010D340(D_0087F7B0)) {
        return;
    }
    if (D_0087F7C4[0] == 0) {
        if (x->w1C < 5) {
            return;
        }
        if (self->p50->w31C == 0) {
            self->p50->w31C = new CC_003457F0(self);
        }
        func_00345A40(self->p50->w31C, func_000FDA10(x, 4));
    } else {
        s32 n = x->w1C;
        if (n >= 4) {
            if (self->p50->w31C == 0) {
                self->p50->w31C = new CC_003457F0(self);
            }
            func_00345A40(self->p50->w31C, func_000FDA10(x, 3));
        }
        if (n >= 5) {
            if (self->p50->w264 == 0) {
                self->p50->w264 = new CC_003457F0(self);
            }
            func_00345A40(self->p50->w264, func_000FDA10(x, 4));
        }
    }
}
