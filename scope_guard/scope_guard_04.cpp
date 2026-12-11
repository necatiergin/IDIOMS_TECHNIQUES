// Scoped state modification veya state restoration.

#include <iostream>
#include <utility>

bool logging_enabled = true;

void process()
{
    auto old_value = std::exchange(
        logging_enabled, false);

    ScopeGuard guard{[old_value] noexcept {
        logging_enabled = old_value;
    }};

    // Logging is temporarily disabled.

    // Some operations...
}
