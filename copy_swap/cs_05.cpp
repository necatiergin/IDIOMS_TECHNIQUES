#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>

class IntArray {
    std::size_t m_size{};
    int* m_data{};

public:
    IntArray() = default;

    explicit IntArray(std::size_t size)
        : m_size{ size },
          m_data{ size ? new int[size]{} : nullptr }
    {
    }

    ~IntArray()
    {
        delete[] m_data;
    }

    IntArray(const IntArray& other)
        : IntArray(other.m_size)
    {
        if (m_size)
            std::copy_n(other.m_data, m_size, m_data);
    }

    IntArray(IntArray&& other) noexcept
        : m_size{ std::exchange(other.m_size, 0) },
          m_data{ std::exchange(other.m_data, nullptr) }
    {
    }

    void swap(IntArray& other) noexcept
    {
        using std::swap;

        swap(m_size, other.m_size);
        swap(m_data, other.m_data);
    }

    friend void swap(IntArray& lhs, IntArray& rhs) noexcept
    {
        lhs.swap(rhs);
    }

    IntArray& operator=(IntArray other) noexcept
    {
        swap(other);

        return *this;
    }

    int& operator[](std::size_t idx) noexcept
    {
        return m_data[idx];
    }

    const int& operator[](std::size_t idx) const noexcept
    {
        return m_data[idx];
    }

    [[nodiscard]]
    std::size_t size() const noexcept
    {
        return m_size;
    }

    [[nodiscard]]
    const int* data() const noexcept
    {
        return m_data;
    }
};

static_assert(std::is_copy_constructible_v<IntArray>);
static_assert(std::is_move_constructible_v<IntArray>);

static_assert(std::is_copy_assignable_v<IntArray>);
static_assert(std::is_move_assignable_v<IntArray>);

static_assert(std::is_nothrow_move_constructible_v<IntArray>);
static_assert(std::is_nothrow_move_assignable_v<IntArray>);

static_assert(!std::is_nothrow_copy_assignable_v<IntArray>);

static_assert(std::is_nothrow_swappable_v<IntArray>);

int main()
{
    IntArray x(10);
    IntArray y(20);

    y[0] = 42;

    // Copy assignment
    x = y;

    assert(x.size() == 20);
    assert(x[0] == 42);
    assert(x.data() != y.data());

    // Self-copy assignment
    x = x;

    assert(x.size() == 20);
    assert(x[0] == 42);

    // Move assignment
    auto ptr = y.data();

    x = std::move(y);

    assert(x.data() == ptr);
    assert(y.data() == nullptr);
    assert(y.size() == 0);

    // Assignment from a prvalue
    x = IntArray(500);

    assert(x.size() == 500);

    // Self-move assignment
    ptr = x.data();

    x = std::move(x);

    assert(x.data() == ptr);
    assert(x.size() == 500);

    std::cout << "All tests passed\n";
}
