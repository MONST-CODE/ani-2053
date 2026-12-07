#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string etiquette;
    int largeur = 0;
    int hauteur = 0;
    if (!(std::cin >> etiquette >> largeur >> hauteur) ||
        etiquette != "TEXTURE" || largeur <= 0 || hauteur <= 0) {
        return 0;
    }

    std::vector<std::vector<long long>> texture(
        static_cast<std::size_t>(hauteur),
        std::vector<long long>(static_cast<std::size_t>(largeur)));
    for (auto& ligne : texture) {
        for (long long& valeur : ligne) {
            if (!(std::cin >> valeur)) {
                return 0;
            }
        }
    }

    int nombreTests = 0;
    if (!(std::cin >> nombreTests) || nombreTests < 0) {
        return 0;
    }

    int aveugles = 0;
    int echecs = 0;

    for (int test = 0; test < nombreTests; ++test) {
        std::string nom;
        std::string flip;
        if (!(std::cin >> nom >> flip)) {
            return 0;
        }

        std::vector<std::vector<long long>> obtenue(
            static_cast<std::size_t>(hauteur),
            std::vector<long long>(static_cast<std::size_t>(largeur)));
        for (auto& ligne : obtenue) {
            for (long long& valeur : ligne) {
                if (!(std::cin >> valeur)) {
                    return 0;
                }
            }
        }

        const bool flipX = flip.find('X') != std::string::npos;
        const bool flipY = flip.find('Y') != std::string::npos;
        std::vector<std::vector<long long>> attendue(
            static_cast<std::size_t>(hauteur),
            std::vector<long long>(static_cast<std::size_t>(largeur)));

        bool aUnPixelDistinctif = false;
        int pixelX = 0;
        int pixelY = 0;
        long long valeurAttendue = 0;
        int differences = 0;

        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                const int sourceX = flipX ? largeur - 1 - x : x;
                const int sourceY = flipY ? hauteur - 1 - y : y;
                attendue[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] =
                    texture[static_cast<std::size_t>(sourceY)][static_cast<std::size_t>(sourceX)];

                if (!aUnPixelDistinctif &&
                    attendue[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] !=
                        texture[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)]) {
                    aUnPixelDistinctif = true;
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendue[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
                }
            }
        }

        if (!aUnPixelDistinctif) {
            ++aveugles;
            std::cout << nom << " AVEUGLE\n";
            continue;
        }

        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                if (obtenue[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] !=
                    attendue[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)]) {
                    ++differences;
                }
            }
        }

        if (differences == 0) {
            std::cout << nom << " PIXEL " << pixelX << ' ' << pixelY
                      << " ATTENDU " << valeurAttendue << " OK\n";
        } else {
            ++echecs;
            std::cout << nom << " PIXEL " << pixelX << ' ' << pixelY
                      << " ATTENDU " << valeurAttendue << " ECHEC " << differences << '\n';
        }
    }

    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "ECHECS " << echecs << '\n';
    return 0;
}
