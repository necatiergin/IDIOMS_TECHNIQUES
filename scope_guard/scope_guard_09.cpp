#include <iostream>
#include <iomanip>

void print_hex(int value)
{
    auto old_flags = std::cout.flags();

    ScopeGuard guard{[old_flags] noexcept {
        std::cout.flags(old_flags);
    }};

    std::cout << std::hex << value << '\n';
}

int main()
{
    std::cout << 255 << '\n';

    print_hex(255);

    std::cout << 255 << '\n';
}
