#include "common.h"
class UnkVirt_004DBC00_rc {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_004DBC00_rc();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct SC {
    UnkVirt_004DBC00_rc* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
class UnkVirt_004DBC00 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); 
    virtual void v37(f32, int);
};
extern "C" char D_00805710[];
extern "C" UnkVirt_004DBC00* func_00164070(void*);
extern "C" void func_001871F0(UnkVirt_004DBC00*);
extern "C" void func_001856E0(UnkVirt_004DBC00*, int);
extern "C" SP Message_MsgEndBoost_MakeSharedPtr();
extern "C" int func_0016EA00(UnkVirt_004DBC00*);
extern "C" void func_0016E960(UnkVirt_004DBC00*, const char*, int, int, f32, SP);
extern "C" void func_002D6320(void*, int);
extern "C" void func_002F1870(void*, int);
extern "C" void CSonicStateAirBoostLinear_vfunc06(void* a) {
    UnkVirt_004DBC00* o = func_00164070(a);
    func_001871F0(o);
    o->v37(0.5f, 4);
    func_001856E0(o, 0x15);
    {
        SP p = Message_MsgEndBoost_MakeSharedPtr();
        func_0016E960(o, D_00805710, 0xA8, func_0016EA00(o), 0.0f, p);
    }
    func_002D6320((char*)o + 0x3FC, 0);
    func_002F1870((char*)o + 0x410, 0);
}
/* CSonicStateAirBoostLinear_vfunc06 was func_004DBC00 (address 0x004DBC00); evidence: analysis/naming/names.csv */
