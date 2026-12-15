#include <iostream>

template <typename Derived>
class Drawable {
public:
    void draw() const
    {
        std::cout << "Begin drawing\n";
        static_cast<const Derived&>(*this).draw_impl();
        std::cout << "End drawing\n";
    }
};

class Circle : public Drawable<Circle> {
    friend class Drawable<Circle>;

    void draw_impl() const
    {
        std::cout << "Draw a circle\n";
    }
};

class Square : public Drawable<Square> {
    friend class Drawable<Square>;

    void draw_impl() const
    {
        std::cout << "Draw a square\n";
    }
};

int main()
{
    Circle circle;
    Square square;

    circle.draw();
    square.draw();

    const Drawable<Circle>& base = circle;
    base.draw();  // Calls Circle::draw_impl()
}
