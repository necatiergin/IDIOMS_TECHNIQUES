#include <iostream>
#include <exception>

class Exception : public std::exception {
public:
    [[noreturn]] virtual void raise() const = 0;
};

class FileException : public Exception {
public:
    [[noreturn]] void raise() const override
    {
        throw *this;
    }
};

class NetworkException : public Exception {
public:
    [[noreturn]] void raise() const override
    {
        throw *this;
    }
};

void send_exception(const Exception& ex)
{
    ex.raise();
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
