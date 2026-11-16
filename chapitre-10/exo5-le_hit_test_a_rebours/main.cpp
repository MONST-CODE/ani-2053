#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Image {
    std::string name;
    double x = 0.0, y = 0.0;
    double halfWidth = 0.0, halfHeight = 0.0;
};

static bool contains(const Image& image, double px, double py) {
    return std::abs(px - image.x) <= image.halfWidth
        && std::abs(py - image.y) <= image.halfHeight;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<Image> images;
    images.reserve(n > 0 ? static_cast<std::size_t>(n) : 0U);

    for (int i = 0; i < n; ++i) {
        Image image;
        double width = 0.0, height = 0.0, scale = 0.0;
        std::cin >> image.name >> image.x >> image.y >> width >> height >> scale;
        image.halfWidth = width * scale / 2.0;
        image.halfHeight = height * scale / 2.0;
        images.push_back(image);
    }

    int q = 0;
    std::cin >> q;
    int errors = 0;
    for (int k = 1; k <= q; ++k) {
        double x = 0.0, y = 0.0;
        std::cin >> x >> y;

        std::string reverse = "AUCUN";
        std::string forward = "AUCUN";
        for (std::size_t i = images.size(); i > 0; --i) {
            if (contains(images[i - 1], x, y)) {
                reverse = images[i - 1].name;
                break;
            }
        }
        for (const Image& image : images) {
            if (contains(image, x, y)) {
                forward = image.name;
                break;
            }
        }
        if (reverse != forward) ++errors;
        std::cout << "CLIC " << k << ' ' << reverse << ' ' << forward << '\n';
    }
    std::cout << "ERREURS " << errors << '\n';
    return 0;
}
