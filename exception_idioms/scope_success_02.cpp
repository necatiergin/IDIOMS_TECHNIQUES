#include <exception>
#include <type_traits>
#include <utility>
#include <functional>

template <typename F>
class [[nodiscard]] ScopeSuccess {
    static_assert(std::is_nothrow_invocable_v<F&>);
    static_assert(std::is_nothrow_destructible_v<F>);

    F m_func;
    int m_count;
    bool m_active{ true };

public:
    template <typename Fn>
    explicit ScopeSuccess(Fn&& func)
        noexcept(std::is_nothrow_constructible_v<F, Fn&&>)
        : m_func(std::forward<Fn>(func)),
        m_count(std::uncaught_exceptions())
    {}

    ScopeSuccess(const ScopeSuccess&) = delete;
    ScopeSuccess& operator=(const ScopeSuccess&) = delete;

    ~ScopeSuccess() 
    {
        if (m_active &&
            std::uncaught_exceptions() <= m_count) {
            std::invoke(m_func);
        }
    }

    void release() noexcept
    {
        m_active = false;
    }
};

template <typename F>
ScopeSuccess(F&&) -> ScopeSuccess<std::decay_t<F>>;

