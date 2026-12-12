#include <iostream>
#include <exception>
#include <stdexcept>

class NetworkException {};
class FileException {};
class DatabaseException {};

void handle_exception(std::exception_ptr eptr)
{
    if (!eptr) {
        throw std::invalid_argument{
            "Null exception_ptr"
        };
    }

    try {
        std::rethrow_exception(eptr);
    }
    catch (const NetworkException&) {
        std::cout << "NetworkException is handled\n";
    }
    catch (const FileException&) {
        std::cout << "FileException is handled\n";
    }
    catch (const DatabaseException&) {
        std::cout << "DatabaseException is handled\n";
    }
}

int main()
{
    try {
        throw FileException{};
    }
    catch (...) {
        handle_exception(std::current_exception());
    }
}
