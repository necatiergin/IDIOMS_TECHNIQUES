#include <iostream>
#include <stdexcept>

struct X {
    X()
    {
        std::cout << "X default constructor\n";
    }

    X(const X&) = delete;
    X(X&&) = delete;
};

struct Y {
    Y()
    {
        std::cout << "Y default constructor\n";
        throw std::runtime_error("Y Error");
    }

    Y(const Y&) = delete;
    Y(Y&&) = delete;
};

struct Z {
    Z()
    {
        std::cout << "Z default constructor\n";
    }

    Z(const Z&) = delete;
    Z(Z&&) = delete;
};

class Nec {
    X mx;
    Y my;
    Z mz;

    enum TrackerType { NONE, ONE, TWO, THREE, BODY };

public:
    Nec(TrackerType tracker = NONE)
        try
    : mx((tracker = ONE, X{}))
        , my((tracker = TWO, Y{}))
        , mz((tracker = THREE, Z{}))
    {
        tracker = BODY;
    }
    catch (const std::exception& e)
    {
        switch (tracker) {
        case ONE:
            std::cout << "Initialization of mx failed\n";
            break;

        case TWO:
            std::cout << "Initialization of my failed\n";
            break;

        case THREE:
            std::cout << "Initialization of mz failed\n";
            break;

        case BODY:
            std::cout << "Constructor body failed\n";
            break;

        default:
            break;
        }

        throw;
    }
};

int main()
{
    try {
        Nec mynec;
    }
    catch (const std::exception& e) {
        std::cout << "Exception caught: " << e.what() << '\n';
    }
}
