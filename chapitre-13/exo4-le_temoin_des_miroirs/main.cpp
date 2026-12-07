#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string etiquette;
    std::string moteur;
    if (!(std::cin >> etiquette >> moteur) || etiquette != "MOTEUR") {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long x = 0;
        long long y = 0;
        long long largeur = 0;
        long long hauteur = 0;
        int flipX = 0;
        int flipY = 0;
        if (!(std::cin >> nom >> x >> y >> largeur >> hauteur >> flipX >> flipY)) {
            return 0;
        }

        const long long attenduU0 = flipX != 0 ? x + largeur : x;
        const long long attenduV0 = flipY != 0 ? y + hauteur : y;
        const long long attenduU1 = flipX != 0 ? x : x + largeur;
        const long long attenduV1 = flipY != 0 ? y : y + hauteur;

        long long u0 = x;
        long long v0 = y;
        long long u1 = x + largeur;
        long long v1 = y + hauteur;
        if (moteur == "AVEC_CORRECTION") {
            u0 = attenduU0;
            v0 = attenduV0;
            u1 = attenduU1;
            v1 = attenduV1;
        }

        std::string verdict;
        if (flipX == 0 && flipY == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else if (u0 == attenduU0 && v0 == attenduV0 &&
                   u1 == attenduU1 && v1 == attenduV1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            ++echecs;
        }

        std::cout << nom << ' ' << u0 << ' ' << v0 << ' ' << u1 << ' ' << v1
                  << ' ' << verdict << '\n';
    }

    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';
    return 0;
}
