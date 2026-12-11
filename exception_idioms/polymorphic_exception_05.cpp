#include <iostream>

class Exception {
public:
    virtual ~Exception() = default;
};

class FileException : public Exception {};
class NetworkException : public Exception {};

template <typename E>
[[noreturn]] void send_exception(const E& ex)
{
    throw ex;
}


int main(void)
{
    FileException fex;
    Exception& e{ fex };

    try {
        send_exception(e);
    }
    catch (const FileException&) {
        std::cout << "FileException\n";
    }
    catch (Exception&) {
        std::cout << "Exception\n";
    }
}
