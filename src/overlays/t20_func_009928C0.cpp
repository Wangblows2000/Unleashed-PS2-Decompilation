#include "common.h"
struct boost_detail_sp_counted_base_GAIA_2ND {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base_GAIA_2ND() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base_GAIA_2ND() {}
};
struct std_exception_GAIA_2ND {
    virtual ~std_exception_GAIA_2ND() {}
};
struct std_bad_alloc_GAIA_2ND : std_exception_GAIA_2ND {
};
extern "C" {
void func_000D15C0(const std_exception_GAIA_2ND& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND();
};
struct CMessageTypeSet_GAIA_2ND : CMessage_GAIA_2ND {
    CMessageTypeSet_GAIA_2ND() {}
    virtual ~CMessageTypeSet_GAIA_2ND();
};
extern "C" void func_001F9760(void* self, const void* v);
struct CVector_GAIA_2ND {
    f32 x;
    f32 y;
    f32 z;
    CVector_GAIA_2ND(const void* v) { func_001F9760(this, v); }
    virtual ~CVector_GAIA_2ND();
};
struct CC_00995FF0 {
    u32 v[3];
    CC_00995FF0(const void* a);
};
struct Message_MsgDamage_GAIA_2ND : CMessageTypeSet_GAIA_2ND {
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    CVector_GAIA_2ND unk20;
    CVector_GAIA_2ND unk30;
    CVector_GAIA_2ND unk40;
    CC_00995FF0 unk50;
    u32 unk5C;
    Message_MsgDamage_GAIA_2ND(u32 a, u32 a2, const void* b, const void* c, const void* d) : unk10(a), unk14(a2), unk20(b), unk30(c), unk40(b), unk50(d) {
    }
    virtual ~Message_MsgDamage_GAIA_2ND();
};
struct C_0086F350 : boost_detail_sp_counted_base_GAIA_2ND {
    Message_MsgDamage_GAIA_2ND* px_;
    C_0086F350(Message_MsgDamage_GAIA_2ND* p) : px_(p) {}
    virtual ~C_0086F350();
};
extern "C" void func_00985540(void* pn, Message_MsgDamage_GAIA_2ND* p, Message_MsgDamage_GAIA_2ND* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base_GAIA_2ND* pi_;
    UnkSharedCount(Message_MsgDamage_GAIA_2ND* p) : pi_(0) {
        pi_ = new C_0086F350(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc_GAIA_2ND());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgDamage_GAIA_2ND* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgDamage_GAIA_2ND* p) : px(p), pn(p) { func_00985540(&pn, p, p); }
};
extern "C" UnkSharedPtr func_009928C0(const u32& a, const u32& a2, const void* b, const void* c, const void* d) {
    HeapStack_Push(2);
    Message_MsgDamage_GAIA_2ND* p = new Message_MsgDamage_GAIA_2ND(a, a2, b, c, d);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
