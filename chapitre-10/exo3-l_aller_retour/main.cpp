#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

static double cleanZero(double value, int precision) {
    const double scale = std::pow(10.0, precision);
    if (std::round(value * scale) == 0.0) return 0.0;
    return value;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    double width = 0.0, height = 0.0;
    if (!(std::cin >> width >> height)) return 0;

    double cx = 0.0, cy = 0.0, zoom = 1.0;
    std::string command;
    while (std::cin >> command) {
        if (command == "VERS_MONDE") {
            double px = 0.0, py = 0.0;
            std::cin >> px >> py;
            const double x = cx + (px - width / 2.0) / zoom;
            const double y = cy + (py - height / 2.0) / zoom;
            std::cout << std::fixed << std::setprecision(2)
                      << "MONDE " << cleanZero(x, 2) << ' ' << cleanZero(y, 2) << '\n';
        } else if (command == "VERS_PIXEL") {
            double mx = 0.0, my = 0.0;
            std::cin >> mx >> my;
            const double x = (mx - cx) * zoom + width / 2.0;
            const double y = (my - cy) * zoom + height / 2.0;
            std::cout << std::fixed << std::setprecision(2)
                      << "PIXEL " << cleanZero(x, 2) << ' ' << cleanZero(y, 2) << '\n';
        } else if (command == "DEPLACE") {
            double dx = 0.0, dy = 0.0;
            std::cin >> dx >> dy;
            cx -= dx / zoom;
            cy -= dy / zoom;
        } else if (command == "ZOOM") {
            double factor = 1.0, px = 0.0, py = 0.0;
            std::cin >> factor >> px >> py;
            const double anchorX = cx + (px - width / 2.0) / zoom;
            const double anchorY = cy + (py - height / 2.0) / zoom;
            zoom *= factor;
            if (zoom < 0.02) zoom = 0.02;
            if (zoom > 64.0) zoom = 64.0;
            cx = anchorX - (px - width / 2.0) / zoom;
            cy = anchorY - (py - height / 2.0) / zoom;
        } else if (command == "GRILLE") {
            double minPixels = 0.0;
            std::cin >> minPixels;
            double spacing = 1.0;
            while (spacing * zoom < minPixels) {
                if (spacing > std::numeric_limits<double>::max() / 2.0) break;
                spacing *= 2.0;
            }
            while (spacing > 0.0 && spacing * 0.5 * zoom >= minPixels) {
                const double next = spacing * 0.5;
                if (next == spacing) break;
                spacing = next;
            }
            std::cout << std::fixed << std::setprecision(6)
                      << "GRILLE " << cleanZero(spacing, 6) << '\n';
        } else if (command == "ORIGINE") {
            cx = 0.0;
            cy = 0.0;
            zoom = 1.0;
        }
    }

    std::cout << std::fixed << std::setprecision(2)
              << "CENTRE " << cleanZero(cx, 2) << ' ' << cleanZero(cy, 2) << '\n'
              << "ZOOM " << cleanZero(zoom, 2) << '\n';
    return 0;
}
