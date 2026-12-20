template <
    typename T,
    template <typename> class StoragePolicy,
    template <typename> class LoggingPolicy
>
class Container
    : private StoragePolicy<T>,
    private LoggingPolicy<T> {

public:
    void insert(const T& value)
    {
        StoragePolicy<T>::store(value);
        LoggingPolicy<T>::log(value);
    }
};
