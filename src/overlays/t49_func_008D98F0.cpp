#include "common.h"
class UnkVirt_008D98F0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    void func_008D7850();
    void func_008D7A30();
    void func_008D87F0();
    void func_008D8A80();
    void func_008D94E0();
    void func_008D9810();
    void func_008D9BE0();
    u8 pad20[0xA18 - 0x20];
    s32 unkA18;
    u8 padA1C[0xA38 - 0xA1C];
    s32 unkA38;
    s32 unkA3C;
    s32 unkA40;
    void SetState(s32 s) {
        void (UnkVirt_008D98F0::*tbl[7])() = {
            &UnkVirt_008D98F0::func_008D7850, &UnkVirt_008D98F0::func_008D7A30, &UnkVirt_008D98F0::func_008D87F0,
            &UnkVirt_008D98F0::func_008D8A80, &UnkVirt_008D98F0::func_008D94E0, &UnkVirt_008D98F0::func_008D9810,
            &UnkVirt_008D98F0::func_008D9BE0 };
        unkA40 = unkA3C;
        unkA3C = s;
        unkA38 = 0;
        (this->*tbl[unkA3C])();
    }
};
extern "C" void func_008D98F0(UnkVirt_008D98F0* self) {
    if (self->v28()) {
        if (self->unkA40 == 1) {
            self->SetState(1);
        } else {
            self->SetState(2);
        }
        self->unkA18 = 1;
    }
}
