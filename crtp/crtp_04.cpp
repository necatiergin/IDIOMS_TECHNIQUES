template <typename Derived>
struct Base {
    //using value_type = typename Derived::value_type;
    // Too early when Base<Item> is instantiated as a base class.

    void work()
    {
        using value_type = typename Derived::value_type;
        value_type value{};
        (void)value;
    }
};

struct Item : Base<Item> {
    using value_type = int;
};

int main()
{
    Item item;
    item.work();
}
