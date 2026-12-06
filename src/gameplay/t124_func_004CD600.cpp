#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
typedef CVector V;
class CMessage {
public:
    s32 f0; s32 f4; s32 f8;
    CMessage() : f0(0) {}
    virtual ~CMessage() {}
};
class Message_MsgGetPosition : public CMessage {
public:
    V* p;
    Message_MsgGetPosition(V* v) : p(v) {}
    virtual ~Message_MsgGetPosition() {}
};
class Message_MsgIsForwardAutoRunMode : public CMessage {
public:
    u8 b; s32 i;
    Message_MsgIsForwardAutoRunMode() : b(0), i(4) {}
    virtual ~Message_MsgIsForwardAutoRunMode() {}
};
class O { public: char pad[0x1C]; virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();virtual void v60();virtual void v61();virtual void v62();
    virtual void v63(void*); virtual void w64();virtual void w65();virtual void w66();virtual void w67();virtual void w68();virtual void w69();virtual void w70();virtual void w71();virtual void w72();virtual void w73();virtual void w74();virtual void w75();virtual void w76();virtual void w77();virtual void w78();virtual void w79();virtual void w80();virtual void w81();virtual void w82();virtual void w83();virtual void w84();virtual void w85();virtual void w86();virtual void w87();virtual void w88();virtual void w89();virtual void w90();virtual void w91();virtual void w92();virtual void w93();virtual void w94();virtual void w95();virtual void w96();virtual void w97();virtual void w98();virtual void w99();virtual void w100();virtual void w101();virtual void w102();virtual void w103();virtual void w104();virtual void w105();virtual void w106();virtual void w107();virtual void w108();virtual void w109();virtual void w110();virtual void w111();virtual void w112();virtual void w113();virtual void w114();virtual void w115();virtual void w116();virtual void w117();virtual void w118();virtual void w119();virtual void w120();virtual void w121();virtual void w122();virtual void w123();virtual void w124();virtual void w125();virtual void w126();virtual void w127();virtual void w128();virtual void w129(); virtual void v130(void*); };
struct Self {
    char pad0[0xC0]; char mC0[0xD0];
    u32 f190; u32 f194; u32 f198; u32 f19C; f32 f1A0; f32 f1A4; s32 f1A8; void* arr[(0x3AC - 0x1AC) / 4]; s32 f3AC;
};
extern "C" {
extern void* D_00872F48;
O* func_001ED790(void*, s32, s32);
V func_001F9D00(void*);
V func_001F9C80(void*);
V func_000ED2F0(const V*, const V*);
V func_000ED300(const V*, const V*);
f32 func_001F93A0(const V*);
V func_001F93C0(const V*);
V func_0016F6D0(const V*, f32);
V func_000DB420(V*, const V*);
void func_004CD950(Self*);
void func_004CD910(Self*);
void* func_000D6BD0(u32);
void* GimRing_Construct2(void*, V*, s32);
}
extern "C" void func_004CD600(Self* self) {
    O* o = func_001ED790(D_00872F48, 0, 0);
    {
        V pos;
        Message_MsgGetPosition q(&pos);
        o->v63(&q);
        f32 d = func_001F93A0(&func_000ED2F0(&pos, &func_001F9D00(self->mC0)));
        if (d < self->f1A4) return;
    }
    {
        Message_MsgIsForwardAutoRunMode r;
        o->v130(&r);
        if (!r.b) return;
        if ((r.i == 1) == self->f1A8) {
            func_004CD950(self);
        } else {
            func_004CD910(self);
            return;
        }
    }
    V c;
    if (!self->f3AC) return;
    for (s32 i = 0; i < self->f19C; i++) {
        void** slot = &self->arr[i];
        if (!*slot) {
            func_000DB420(&c, &func_000ED300(&func_001F9D00(self->mC0),
                &func_0016F6D0(&func_001F93C0(&func_001F9C80(self->mC0)), (f32)i * self->f1A0)));
            void* m = func_000D6BD0(0x1B0);
            *slot = m ? GimRing_Construct2(m, &c, 0) : m;
            return;
        }
    }
    self->f3AC = 0;
}
