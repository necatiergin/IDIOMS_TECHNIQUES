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

#include <cstdlib>
#include <memory>
#include <new>
#include <cstddef>

template <typename T>
struct MallocCreator {
    static_assert(alignof(T) <= alignof(std::max_align_t));

    static T* create()
    {
        void* mem = std::malloc(sizeof(T));

        if (!mem)
            throw std::bad_alloc{};

        try {
            return std::construct_at(
                static_cast<T*>(mem)
            );
        }
        catch (...) {
            std::free(mem);
            throw;
        }
    }

    static void destroy(T* ptr)
    {
        std::destroy_at(ptr);
        std::free(ptr);
    }
};

template <typename T,
          template <typename> class CreationPolicy>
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

#include <string>

int main()
{
    ObjectManager<std::string, NewCreator> m1;
    ObjectManager<std::string, MallocCreator> m2;

    auto p1 = m1.create_object();
    auto p2 = m2.create_object();

    m1.destroy_object(p1);
    m2.destroy_object(p2);
}
