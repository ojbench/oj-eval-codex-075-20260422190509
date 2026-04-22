#include <bits/stdc++.h>
#include "str.hpp"

int main() {
    // Simple self-checks to exercise API; no I/O requirement specified
    str a; // empty
    str b('x');
    str c((const char*&&)"hello");
    str d = c;
    d[0] = 'H';

    std::vector<str> parts{str((const char*&&)"1"), str((const char*&&)"2"), str((const char*&&)"3")};
    str sep((const char*&&)", ");
    str joined = sep.join(parts);
    (void)joined;

    str sliced = c.slice(1, 4);
    (void)sliced;

    // No specific input/output defined. Return 0 for build.
    return 0;
}

