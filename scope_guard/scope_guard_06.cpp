// logging operation

#include <cstdio>

void process()
{
    std::puts("Entering process");

    ScopeGuard guard{[] noexcept {
        std::puts("Leaving process");
    }};

    // Some operations...

    if (/* some condition */ false)
        return;

    // More operations...
}
