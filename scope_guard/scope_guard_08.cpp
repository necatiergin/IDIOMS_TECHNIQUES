#include <cstdio>
#include <string>

void process(const std::string& temp_path)
{
    // Assume that temp_path identifies a temporary
    // file owned by this operation.

    ScopeGuard guard{[&temp_path] noexcept {
        std::remove(temp_path.c_str());
    }};

    // Process the temporary file...
}
