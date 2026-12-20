#include <vector>

template <
    typename T,
    template <typename> class ContainerPolicy
>
class Collection {
    ContainerPolicy<T> m_data;
};

#include <array>

template <typename T>
using Array100 = std::array<T, 100>;

template <typename T>
using Array500 = std::array<T, 500>;

Collection<int, Array100> c1;

Collection<double, Array500> c2;

template <std::size_t N>
struct FixedCapacity {
    template <typename T>
    using Container = std::array<T, N>;
};

Collection<int, FixedCapacity<100>::Container> c1;

Collection<int, FixedCapacity<500>::Container> c2;

Collection<double, FixedCapacity<1000>::Container> c3;
