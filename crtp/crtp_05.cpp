#include <cassert>

template <typename Derived>
struct Addable {
    friend Derived operator+(Derived lhs, const Derived& rhs)
    {
        lhs += rhs;
        return lhs;
    }
};

class Distance : public Addable<Distance> {
public:
    explicit constexpr Distance(int meters) : meters_{ meters } {}

    Distance& operator+=(const Distance& rhs)
    {
        meters_ += rhs.meters_;
        return *this;
    }

    int meters() const
    {
        return meters_;
    }

private:
    int meters_;
};

int main()
{
    const Distance a{ 120 };
    const Distance b{ 30 };

    const Distance sum = a + b;

    assert(sum.meters() == 150);
    assert(a.meters() == 120);
}
