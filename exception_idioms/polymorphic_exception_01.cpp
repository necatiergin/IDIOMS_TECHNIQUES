#include <iostream>

class Exception {
public:
    virtual ~Exception() = default;
};

class FileException : public Exception {};
class NetworkException : public Exception {};

void send_exception(const Exception& ex)
{
    throw ex;
}

int main()
{
    FileException ex;

    try {
        send_exception(ex);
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
