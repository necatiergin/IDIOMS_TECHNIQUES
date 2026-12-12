// scope_fail implementation

#include <exception>
#include <utility>
#include <type_traits>

template <typename F>
class scope_fail {
public:
    explicit scope_fail(F func)
        : m_func(std::move(func)),
        m_count(std::uncaught_exceptions())
    {
        static_assert(std::is_nothrow_invocable_v<F&>);
    }

    ~scope_fail() noexcept
    {
        if (std::uncaught_exceptions() > m_count)
            m_func();
    }

    scope_fail(const scope_fail&) = delete;
    scope_fail& operator=(const scope_fail&) = delete;

private:
    F m_func;
    int m_count;
};

#include <iostream>
#include <stdexcept>


void foo(bool fail)
{
    scope_fail guard{ []() noexcept {
        std::cout << "Rollback operation\n";
    } };

    std::cout << "Operation started\n";

    if (fail)
        throw std::runtime_error{ "operation failed" };

    std::cout << "Operation completed\n";
}

int main()
{
    foo(false);

    std::cout << "----------------\n";

    try {
        foo(true);
    }
    catch (...) {
        std::cout << "Exception caught\n";
    }
}
