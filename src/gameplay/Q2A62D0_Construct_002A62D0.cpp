#include "common.h"
struct R { s64 a, b; R(const R& o); };
class Q2A62D0 { public: s64 a, b; Q2A62D0(R o); };
Q2A62D0::Q2A62D0(R o) : a(o.a), b(o.b) {}
