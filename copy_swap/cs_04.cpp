//copy assignment may be noexcept

#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

class Myclass {
public:
    Myclass() = default;

    Myclass(const Myclass&)
    {
        std::cout << "Copy constructor\n";

        throw std::runtime_error("Copy failed");
    }

    Myclass(Myclass&&) noexcept
    {
        std::cout << "Move constructor\n";
    }

    void swap(Myclass&) noexcept
    {
        std::cout << "swap\n";
    }

    Myclass& operator=(Myclass other) noexcept
    {
        std::cout << "operator=\n";

        swap(other);

        return *this;
    }
};

int main()
{
    Myclass x, y;

    try {
        x = y;
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << '\n';
    }

    std::cout << "----------------\n";

    x = std::move(y);
}
