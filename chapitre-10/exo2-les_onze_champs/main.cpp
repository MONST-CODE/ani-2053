#include <iostream>
#include <string>
#include <iomanip>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    int remains = 0;
    int changes = 0;

    for (int k = 1; k <= n; ++k) {
        long long id = 0;
        double x = 0.0, y = 0.0, scale = 0.0, rotation = 0.0, opacity = 0.0;
        int mirrorX = 0, mirrorY = 0, selected = 0;
        long long width = 0, height = 0, bytes = 0;
        std::string path;
        if (!(std::cin >> id >> x >> y >> scale >> rotation >> opacity
                      >> mirrorX >> mirrorY >> width >> height >> selected >> path >> bytes)) {
            return 0;
        }

        if (bytes == 0) {
            std::cout << "ITEM " << k << " SAUTE\n";
            continue;
        }

        ++remains;
        std::cout << "ITEM " << k << ' ' << remains;
        bool any = false;
        if (id != 0) { std::cout << " id"; any = true; ++changes; }
        if (selected != 0) { std::cout << " selected"; any = true; ++changes; }
        if (path != "-") { std::cout << " sourcePath"; any = true; ++changes; }
        if (!any) std::cout << " AUCUN";
        std::cout << '\n';
    }

    std::cout << "RESTENT " << remains << '\n';
    std::cout << "CHANGES " << changes << '\n';
    return 0;
}
