#include "common.h"
struct R2A6530 { s64 a, b; R2A6530(const R2A6530& o); };
class Q2A6530 { public: s64 a, b; Q2A6530(R2A6530 o); };
Q2A6530::Q2A6530(R2A6530 o) : a(o.a), b(o.b) {}
