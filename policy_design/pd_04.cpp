#include <concepts>

template <typename P, typename T>
concept CreationPolicyFor = requires(T* ptr) {
    { P::create() } -> std::same_as<T*>;
    { P::destroy(ptr) } -> std::same_as<void>;
};

template <
    typename T,
    template <typename> class CreationPolicy
>
    requires CreationPolicyFor<CreationPolicy<T>, T>
class ObjectManager {
public:
    T* create_object()
    {
        return CreationPolicy<T>::create();
    }

    void destroy_object(T* ptr)
    {
        CreationPolicy<T>::destroy(ptr);
    }
};

template <typename T>
struct NewCreator {
    static T* create()
    {
        return new T{};
    }

    static void destroy(T* ptr)
    {
        delete ptr;
    }
};
