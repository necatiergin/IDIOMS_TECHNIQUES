#include <string>
#include <sstream>
#include <iostream>

namespace details {
    class InputField {
        std::string raw;

        template<typename T>
        T convert() const {
            std::istringstream iss(raw);
            T val{};
            iss >> val;
            return val;
        }
    public:
        InputField(std::string s) : raw(std::move(s)) {}
        operator int() const { return convert<int>(); }
        operator double() const { return convert<double>(); }
        operator long() const { return convert<long>(); }
        operator bool() const { return raw == "true" || raw == "1"; }
        //...
    };
}

details::InputField convert(const std::string& s)
{
    return details::InputField{ s };
}

int main()
{

    int i = convert("89345");
    double d = convert("345.8546");
    bool b = convert("true");

    std::cout << i << " " << d << " " << std::boolalpha << b << '\n';
}
