#include "common.h"
extern "C" {
extern void* D_00872D88;
extern s8 D_00874354;
extern u8 D_009A6480[];
extern u8 D_009A6850[];
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_00109F00(void* m, s32 a, void* b);
}
static inline void* Mgr1() {
    if (!D_00872D88) {
        if (!D_00874354) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A6850);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
class V {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32 a, s32 b);
};
struct BB { s32 x; };
class S : public V, public BB {};
extern "C" void func_0099A300(S* s);
extern "C" void func_0099A430(S* s);
extern "C" s32 func_0099A920(S* s, s32 a, s32 b, s32 c);
extern "C" void func_00999FD0(S* s) {
    func_00109F00(Mgr1(), 1, (BB*)s);
    func_0099A300(s);
    func_0099A430(s);
    s->v19(4, 0x020003E8);
    func_0099A920(s, 0x181FAE, 0, -1);
}
