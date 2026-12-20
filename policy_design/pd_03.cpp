#include <iostream>
#include <vector>
#include <cstddef>

template <typename Host>
struct SizeLogging {
    static void after_insert(const Host& host)
    {
        std::cout << "Current size: "
                  << host.size() << '\n';
    }
};

template <typename Host>
struct NoLogging {
    static void after_insert(const Host&)
    {
    }
};

template <
    typename T,
    template <typename> class LoggingPolicy
>
class Collection {
    std::vector<T> m_data;

    using Self = Collection<T, LoggingPolicy>;

public:
    void insert(const T& value)
    {
        m_data.push_back(value);

        LoggingPolicy<Self>::after_insert(*this);
    }

    std::size_t size() const
    {
        return m_data.size();
    }
};

int main()
{
    Collection<int, SizeLogging> c1;
    Collection<int, NoLogging> c2;

    c1.insert(10);
    c1.insert(20);
    c1.insert(30);

    c2.insert(40);
}
