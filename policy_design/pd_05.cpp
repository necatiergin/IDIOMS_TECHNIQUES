#include <vector>
#include <array>
#include <cstddef>

template <typename T>
class DynamicStorage {
    std::vector<T> m_data;

public:
    explicit DynamicStorage(std::size_t n)
        : m_data(n)
    {}

    T& get(std::size_t index)
    {
        return m_data[index];
    }

    std::size_t size() const
    {
        return m_data.size();
    }
};

#include <stdexcept>

template <typename T>
class FixedStorage {
    std::array<T, 1024> m_data{};
    std::size_t m_size;

public:
    explicit FixedStorage(std::size_t n)
        : m_size(n)
    {
        if (n > m_data.size())
            throw std::length_error{ "Capacity exceeded" };
    }

    T& get(std::size_t index)
    {
        return m_data[index];
    }

    std::size_t size() const
    {
        return m_size;
    }
};

#include <stdexcept>
#include <cassert>

struct ThrowChecking {
    static void check(std::size_t index,
        std::size_t size)
    {
        if (index >= size)
            throw std::out_of_range{ "Invalid index" };
    }
};

struct AssertChecking {
    static void check(std::size_t index,
        std::size_t size)
    {
        assert(index < size);
    }
};

struct NoChecking {
    static void check(std::size_t, std::size_t)
    {}
};

template <
    typename T,
    template <typename> class StoragePolicy = DynamicStorage,
    typename CheckingPolicy = ThrowChecking
>
class Buffer {
    StoragePolicy<T> m_storage;

public:
    explicit Buffer(std::size_t n)
        : m_storage(n)
    {}

    T& operator[](std::size_t index)
    {
        CheckingPolicy::check(index, m_storage.size());

        return m_storage.get(index);
    }

    std::size_t size() const
    {
        return m_storage.size();
    }
};

int main()
{
    Buffer<int> b1(100);

    Buffer<int, FixedStorage> b2(100);

    Buffer<double, DynamicStorage, NoChecking> b3(200);

    Buffer<double, FixedStorage, AssertChecking> b4(200);

    b1[10] = 45;
    b2[20] = 67;
    b3[30] = 3.14;
    b4[40] = 2.71;
}
