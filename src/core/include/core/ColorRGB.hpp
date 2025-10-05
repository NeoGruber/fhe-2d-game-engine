#ifndef RGB_HPP
#define RGB_HPP

#include <cstdint>

namespace core {
    class ColorRGB {
       public:
        uint8_t r, g, b;

        ColorRGB() : r(0), g(0), b(0) {}
        ColorRGB(const uint8_t r, const uint8_t g, const uint8_t b) : r(r), g(g), b(b) {}

        // Overloaded operators for convenience
        ColorRGB operator+(const ColorRGB& other) const { return ColorRGB(r + other.r, g + other.g, b + other.b); }

        ColorRGB operator-(const ColorRGB& other) const { return ColorRGB(r - other.r, g - other.g, b - other.b); }

        ColorRGB operator*(float scalar) const {
            return ColorRGB(static_cast<uint8_t>(r * scalar), static_cast<uint8_t>(g * scalar),
                            static_cast<uint8_t>(b * scalar));
        }

        ColorRGB operator/(float scalar) const {
            return ColorRGB(static_cast<uint8_t>(r / scalar), static_cast<uint8_t>(g / scalar),
                            static_cast<uint8_t>(b / scalar));
        }

        bool operator==(const ColorRGB& other) const { return r == other.r && g == other.g && b == other.b; }

        bool operator!=(const ColorRGB& other) const { return !(*this == other); }
    };

}  // namespace core
#endif  // RGB_HPP
