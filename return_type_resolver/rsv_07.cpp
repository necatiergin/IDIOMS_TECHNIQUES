#include <string>

namespace detail {

    class ConversionProxy {
        std::string m_str;

    public:
        explicit ConversionProxy(const std::string& str)
            : m_str{ str }
        {}

        operator int() const
        {
            return std::stoi(m_str);
        }

        operator double() const
        {
            return std::stod(m_str);
        }
    };
}

auto convert(const std::string& str)
{
    return detail::ConversionProxy{ str };
}

int main()
{
    int x = convert("123");
    double y = convert("3.14");
}
