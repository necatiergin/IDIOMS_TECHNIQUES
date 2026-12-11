#include <iostream>
#include <exception>

class Exception : public std::exception {
public:
    [[noreturn]] virtual void raise() const = 0;
};

template <typename Derived>
class PolymorphicException : public Exception {
public:
    [[noreturn]] void raise() const override
    {
        throw static_cast<const Derived&>(*this);
    }
};

class FileException final
    : public PolymorphicException<FileException> {};

class NetworkException final
    : public PolymorphicException<NetworkException> {};

void send_exception(const Exception& ex)
{
    ex.raise();
}

int main()
{
    NetworkException ex;

    try {
        send_exception(ex);
    }
    catch (const NetworkException&) {
        std::cout << "NetworkException caught\n";
    }
    catch (const Exception&) {
        std::cout << "Exception caught\n";
    }
}
