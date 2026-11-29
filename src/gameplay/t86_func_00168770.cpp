#include "common.h"
struct CB {
    long use; long weak;
    virtual ~CB(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SPt { void* px; SC pn; };
struct CO_000DCC90_000D2760 { u32 unk0; u32 unk4; u32 unk8; CO_000DCC90_000D2760(u32 a); ~CO_000DCC90_000D2760(); };
struct V168770 { u32 name; SPt sp; };
struct N168770 { N168770* prev; N168770* next; V168770* val; };
struct It168770 {
    N168770* p;
    It168770(N168770* q) : p(q) {}
    bool operator==(const It168770& o) const { return p == o.p; }
    bool operator!=(const It168770& o) const { return p != o.p; }
    V168770* operator*() const { return p->val; }
    It168770& operator++() { p = p->next; return *this; }
};
struct L168770 {
    s32 cnt; N168770 head;
    It168770 begin() { return It168770(head.next); }
    It168770 end() { return It168770(&head); }
};
extern "C" void func_001692E0(void*);
extern "C" void func_00168B20(void*, const CO_000DCC90_000D2760&, SPt);
extern "C" void func_00168770(void* self, L168770* l) {
    func_001692E0(self);
    if (l->cnt == 0) return;
    for (It168770 it = l->begin(), e = l->end(); it != e; ++it) {
        if ((*it)->name) {
            CO_000DCC90_000D2760 t((*it)->name);
            func_00168B20(self, t, (*it)->sp);
        }
    }
}
