#include <iterator>   
#include <vector>
#include <iostream>

namespace lib {
    struct Rn
    {
        int* p;
        std::size_t n;
    };

    int* begin(Rn r) 
    { 
        std::cout << "lib::begin()\n";
        return r.p; 
    }
    
    int* end(Rn r) { return r.p + r.n; }
}

template <class Range>
void print_all(Range&& r)
{
    using std::begin;
    using std::end;
    for (auto it = begin(r); it != end(r); ++it) {
        std::cout << *it << ' ';
    }
}

int main()
{
    int ar[10]{};

    lib::Rn range{ ar, 10 };

    print_all(range);


}
