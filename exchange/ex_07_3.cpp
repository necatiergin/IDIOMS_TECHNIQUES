#include <iostream>
#include <vector>
#include <functional>
#include <utility>

class EventDispatcher {
    using callback_t = std::function<void()>;

public:
    void defer_event(const callback_t& cb)
    {
        m_callbacks.emplace_back(cb);
    }

    void dispatch_events()
    {
        for (const auto& callback :
            std::exchange(m_callbacks, {})) {
            std::invoke(callback);
        }
    }

private:
    std::vector<callback_t> m_callbacks;
};

int main()
{
    EventDispatcher dispatcher;

    dispatcher.defer_event([&dispatcher] {
        std::cout << "Callback A\n";

        dispatcher.defer_event([] {
            std::cout << "Callback D\n";
            });
        });

    dispatcher.defer_event([&dispatcher] {
        std::cout << "Callback B\n";

        dispatcher.defer_event([] {
            std::cout << "Callback E\n";
            });
        });

    dispatcher.defer_event([] {
        std::cout << "Callback C\n";
        });

    std::cout << "First dispatch:\n";
    dispatcher.dispatch_events();

    std::cout << "\nSecond dispatch:\n";
    dispatcher.dispatch_events();

    std::cout << "\nThird dispatch:\n";
    dispatcher.dispatch_events();
}
