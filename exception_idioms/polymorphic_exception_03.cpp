#include <iostream>

class Exception {
public:
    virtual ~Exception() = default;
};

class FileException : public Exception {};
class NetworkException : public Exception {};

void send_exception(std::exception_ptr eptr)
{
    std::rethrow_exception(eptr);
}

int main()
{
    try {
        send_exception(std::make_exception_ptr(FileException{}));
    }
    catch (const FileException&) {
        std::cout << "FileException caught\n";
    }
    catch (const NetworkException&) {
        std::cout << "NetworkException caught\n";
    }
    catch (const Exception&) {
        std::cout << "Exception caught\n";
    }
}
