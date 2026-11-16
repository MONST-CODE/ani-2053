#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <cmath>
#include <limits>

class Reader {
public:
    explicit Reader(const std::vector<std::uint8_t>& bytes) : bytes_(bytes) {}

    bool readU8(std::uint8_t& value) {
        if (position_ >= bytes_.size()) return false;
        value = bytes_[position_++];
        return true;
    }

    bool readU32(std::uint32_t& value) {
        std::uint8_t b0 = 0, b1 = 0, b2 = 0, b3 = 0;
        if (!readU8(b0) || !readU8(b1) || !readU8(b2) || !readU8(b3)) return false;
        value = static_cast<std::uint32_t>(b0)
              | (static_cast<std::uint32_t>(b1) << 8U)
              | (static_cast<std::uint32_t>(b2) << 16U)
              | (static_cast<std::uint32_t>(b3) << 24U);
        return true;
    }

    bool readF32(float& value) {
        std::uint32_t bits = 0;
        if (!readU32(bits)) return false;
        static_assert(sizeof(float) == sizeof(std::uint32_t) && std::numeric_limits<float>::is_iec559,
                  "f32 exige un float IEEE 754 de quatre octets");
        std::memcpy(&value, &bits, sizeof(value));
        return true;
    }

    bool skip(std::uint32_t count) {
        if (static_cast<std::size_t>(count) > remaining()) return false;
        position_ += static_cast<std::size_t>(count);
        return true;
    }

    std::size_t remaining() const { return bytes_.size() - position_; }

private:
    const std::vector<std::uint8_t>& bytes_;
    std::size_t position_ = 0;
};

static double cleanZero(double value) {
    return std::round(value * 100.0) == 0.0 ? 0.0 : value;
}

static void printFloat(double value) {
    std::cout << std::fixed << std::setprecision(2) << cleanZero(value);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t total = 0;
    if (!(std::cin >> total)) return 0;
    std::vector<std::uint8_t> bytes;
    std::string token;
    for (std::size_t i = 0; i < total; ++i) {
        if (!(std::cin >> token)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        if (token.size() != 2) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        try {
            std::size_t parsed = 0;
            const unsigned long value = std::stoul(token, &parsed, 16);
            if (parsed != token.size() || value > 255UL) {
                std::cout << "TRONQUE\n";
                return 0;
            }
            bytes.push_back(static_cast<std::uint8_t>(value));
        } catch (...) {
            std::cout << "TRONQUE\n";
            return 0;
        }
    }

    Reader reader(bytes);
    std::uint8_t magic[4]{};
    for (std::uint8_t& byte : magic) {
        if (!reader.readU8(byte)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
    }
    if (magic[0] != 0x4E || magic[1] != 0x4B || magic[2] != 0x52 || magic[3] != 0x46) {
        std::cout << "PAS_UNE_PLANCHE\n";
        return 0;
    }

    std::uint32_t version = 0;
    if (!reader.readU32(version)) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    if (version != 1U) {
        std::cout << "VERSION_INCONNUE " << version << '\n';
        return 0;
    }

    float cx = 0.0f, cy = 0.0f, zoom = 0.0f;
    std::uint8_t theme = 0, grid = 0, pad = 0;
    if (!reader.readF32(cx) || !reader.readF32(cy) || !reader.readF32(zoom)
        || !reader.readU8(theme) || !reader.readU8(grid)
        || !reader.readU8(pad) || !reader.readU8(pad)) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    std::uint32_t imageCount = 0;
    if (!reader.readU32(imageCount)) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    struct Image {
        float x, y, scale, rotation, opacity;
        std::uint8_t mirrorX, mirrorY;
        std::uint32_t width, height, size;
    };
    if (static_cast<std::size_t>(imageCount) > reader.remaining() / 36U) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    std::vector<Image> images;
    images.reserve(imageCount);
    for (std::uint32_t i = 0; i < imageCount; ++i) {
        Image image{};
        std::uint8_t ignored = 0;
        if (!reader.readF32(image.x) || !reader.readF32(image.y)
            || !reader.readF32(image.scale) || !reader.readF32(image.rotation)
            || !reader.readF32(image.opacity) || !reader.readU8(image.mirrorX)
            || !reader.readU8(image.mirrorY) || !reader.readU8(ignored)
            || !reader.readU8(ignored) || !reader.readU32(image.width)
            || !reader.readU32(image.height) || !reader.readU32(image.size)
            || !reader.skip(image.size)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        images.push_back(image);
    }

    std::uint32_t strokeCount = 0;
    if (!reader.readU32(strokeCount)) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    struct Stroke {
        std::uint8_t r, g, b, a;
        float width;
        std::vector<std::pair<float, float>> points;
    };
    if (static_cast<std::size_t>(strokeCount) > reader.remaining() / 12U) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    std::vector<Stroke> strokes;
    strokes.reserve(strokeCount);
    for (std::uint32_t i = 0; i < strokeCount; ++i) {
        Stroke stroke{};
        std::uint32_t pointCount = 0;
        if (!reader.readU8(stroke.r) || !reader.readU8(stroke.g)
            || !reader.readU8(stroke.b) || !reader.readU8(stroke.a)
            || !reader.readF32(stroke.width) || !reader.readU32(pointCount)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        if (static_cast<std::size_t>(pointCount) > reader.remaining() / 8U) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        stroke.points.reserve(pointCount);
        for (std::uint32_t p = 0; p < pointCount; ++p) {
            float x = 0.0f, y = 0.0f;
            if (!reader.readF32(x) || !reader.readF32(y)) {
                std::cout << "TRONQUE\n";
                return 0;
            }
            stroke.points.emplace_back(x, y);
        }
        strokes.push_back(stroke);
    }

    std::cout << "VUE "; printFloat(cx); std::cout << ' '; printFloat(cy); std::cout << ' '; printFloat(zoom); std::cout << '\n';
    std::cout << "THEME " << (theme != 0 ? "SOMBRE" : "CLAIR") << '\n';
    std::cout << "GRILLE " << (grid == 0 ? "AFFICHEE" : "CACHEE") << '\n';
    std::cout << "IMAGES " << images.size() << '\n';
    for (std::size_t i = 0; i < images.size(); ++i) {
        const Image& image = images[i];
        std::cout << "IMAGE " << (i + 1) << ' ';
        printFloat(image.x); std::cout << ' '; printFloat(image.y); std::cout << ' ';
        printFloat(image.scale); std::cout << ' '; printFloat(image.rotation); std::cout << ' ';
        printFloat(image.opacity); std::cout << ' ' << (image.mirrorX != 0 ? 1 : 0)
                  << ' ' << (image.mirrorY != 0 ? 1 : 0) << ' '
                  << image.width << ' ' << image.height << ' ' << image.size << '\n';
    }
    std::cout << "TRAITS " << strokes.size() << '\n';
    for (std::size_t i = 0; i < strokes.size(); ++i) {
        const Stroke& stroke = strokes[i];
        std::cout << "TRAIT " << (i + 1) << ' ' << static_cast<unsigned>(stroke.r)
                  << ' ' << static_cast<unsigned>(stroke.g) << ' ' << static_cast<unsigned>(stroke.b)
                  << ' ' << static_cast<unsigned>(stroke.a) << ' ';
        printFloat(stroke.width);
        std::cout << ' ' << stroke.points.size() << '\n';
        for (const auto& point : stroke.points) {
            std::cout << "POINT "; printFloat(point.first); std::cout << ' '; printFloat(point.second); std::cout << '\n';
        }
    }
    return 0;
}
