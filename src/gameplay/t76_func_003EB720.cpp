#include "common.h"
class CMessage {
public:
    s32 a;
    char pad4[8];
    CMessage() : a(0) {}
    virtual ~CMessage() {}
};
class Message_MsgPlayCSD : public CMessage {
public:
    void* p;
    s32 v;
    Message_MsgPlayCSD(void* p_, s32 v_) : p(p_), v(v_) {}
    virtual ~Message_MsgPlayCSD() {}
};
struct S { s32 n0; s32 n4; s32 n8; f32 fC; };
struct O { char pad[0x3E0]; f32 f3E0; };
extern "C" s32 D_00872F48;
extern "C" u8 D_007F51A8[];
extern "C" s32 D_00763170[];
extern "C" void* func_001ED970(s32 a);
extern "C" void func_003A2060(void* a, CMessage* o);
extern "C" void func_003EB720(S* s, O* o) {
    s32 changed = 0;
    s32 cur = s->n4;
    if (cur != s->n0) {
        if (cur == 0) {
            s->n8 = s->n0;
            changed = 1;
        } else {
            s->fC += o->f3E0;
            if (s->fC > 0.3f) {
                s->n8 = s->n0;
                changed = 1;
            }
        }
    } else {
        s->fC = 0.0f;
    }
    if (changed) {
        s->n4 = s->n0;
        if (func_001ED970(D_00872F48)) {
            Message_MsgPlayCSD t(D_007F51A8, D_00763170[s->n0]);
            func_003A2060(func_001ED970(D_00872F48), &t);
        }
    }
}
