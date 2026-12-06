#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_008B4060[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" int func_000E5540(void*, int);
extern "C" void func_00691B00(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const CVector&);
static inline int get_00691910() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_008B4060);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 8);
}
class B1_00691910 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
class B1b_00691910 : public B1_00691910 { public: char pad2[0x48 - 0x20]; };
class B2_00691910 { public: virtual void w0(); };
class CC_Gimmick_2 : public B1b_00691910, public B2_00691910 { public: CC_Gimmick_2(u32*, int); };
struct W15_00691910 { u32 w[15]; };
class GimSonicCollision2 : public CC_Gimmick_2 {
public:
    char pad3[0x170 - 0x4C];
    W15_00691910 m170;
    u8 b1AC, b1AD, b1AE, b1AF;
    GimSonicCollision2(u32* src);
};
GimSonicCollision2::GimSonicCollision2(u32* src) : CC_Gimmick_2(src, get_00691910()) {
    m170 = *(W15_00691910*)src;
    b1AC = 0;
    b1AD = 0;
    b1AE = 0;
    b1AF = 0;
    func_00691B00(this);
    func_001F80F0(this, func_001F9D00((char*)this + 0xC0));
}
/* GimSonicCollision2_Construct was func_00691910 (address 0x00691910); evidence: analysis/naming/names.csv */
