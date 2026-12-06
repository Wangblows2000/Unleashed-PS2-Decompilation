#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
typedef CVector V;
class CMessage {
public:
    s32 a; s32 b; s32 c;
    CMessage() { a = 0; }
    virtual ~CMessage() {}
};
class Message_MsgIsExternalTakeOn : public CMessage {
public:
    bool* out;
    Message_MsgIsExternalTakeOn(bool* p) : out(p) {}
    virtual ~Message_MsgIsExternalTakeOn() {}
};
class UnkVirt_00434EF0 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139(CMessage* vis);
};
struct Elem { char pad[0x20]; char m20[0x40]; f32 f60; char pad64[0xC]; };
struct List { s32 n; char pad[0x7C]; Elem* arr; };
struct World { char pad[0xF0]; V a; V b; };
extern "C" World* D_00872F48;
extern "C" UnkVirt_00434EF0* func_001ED790(void* p, s32 a, s32 b);
extern "C" s32 func_003D5660(V* b, V* a, V* c, void* e);
static inline void visit(bool* found) {
    UnkVirt_00434EF0* w = func_001ED790(D_00872F48, 0, 0);
    if (w) {
        Message_MsgIsExternalTakeOn vis(found);
        w->v139(&vis);
    }
}
extern "C" s32 func_00434EF0(char* self) {
    if (*(s32*)(self + 0x274)) return 0;
    bool found = false;
    visit(&found);
    if (found) return 0;
    V a(D_00872F48->a);
    V b(D_00872F48->b);
    s32 hit = 0;
    s32 i;
    for (i = 0; i < (*(List**)(self + 0x260))->n; i++) {
        V c(0.5f, (*(List**)(self + 0x260))->arr[i].f60, 0.5f);
        if (func_003D5660(&b, &a, &c, (*(List**)(self + 0x260))->arr[i].m20)) {
            hit = 1;
            break;
        }
    }
    s32 r = 0;
    if (*(s32*)(self + 0x278) && hit) {
        *(s32*)(self + 0x278) = 0;
        r = 1;
        *(s32*)(self + 0x27C) = i;
    } else if (!hit) {
        *(s32*)(self + 0x278) = 1;
    }
    return r;
}
