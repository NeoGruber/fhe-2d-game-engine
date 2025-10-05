#ifndef RECT_HPP
#define RECT_HPP

namespace core {
    template<typename T>
    class Rect {
       public:
        T x, y, w, h;

        Rect() : x(0), y(0), w(0), h(0) {}
        Rect(T x, T y, T w, T h) : x(x), y(y), w(w), h(h) {}

        bool contains(T px, T py) const { return px >= x && px <= x + w && py >= y && py <= y + h; }

        void move(T dx, T dy) {
            x += dx;
            y += dy;
        }
    };

    typedef Rect<float> Rectf;
    typedef Rect<int> Recti;
    typedef Rect<unsigned int> Rectui;
}  // namespace core

#endif  // RECT_HPP
