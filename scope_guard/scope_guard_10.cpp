#include <iostream>
#include <stdexcept>

void foo()
{
    ScopeGuard guard{[] noexcept {
        std::puts("Cleanup in foo");
    }};

    std::cout << "foo started\n";

    throw std::runtime_error{"An error occurred"};
}

int main()
{
    try {
        foo();
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << '\n';
    }
}
