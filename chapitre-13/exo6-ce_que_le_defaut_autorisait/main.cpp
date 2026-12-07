#include <iostream>
#include <string>
#include <utility>

using Point = std::pair<long long, long long>;

Point projeter(long long x, long long y, long long centreX, long long centreY,
               long long zoom, long long largeurFenetre, long long hauteurFenetre) {
    return {(x - centreX) * zoom + largeurFenetre / 2,
            (y - centreY) * zoom + hauteurFenetre / 2};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string etiquette;
    long long largeurFenetre = 0;
    long long hauteurFenetre = 0;
    if (!(std::cin >> etiquette >> largeurFenetre >> hauteurFenetre) || etiquette != "FENETRE") {
        return 0;
    }

    long long centreX = 0;
    long long centreY = 0;
    long long zoom = 0;
    if (!(std::cin >> etiquette >> centreX >> centreY >> etiquette >> zoom) || zoom <= 0) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    long long repares = 0;
    long long casses = 0;
    long long intacts = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string genre;
        long long x = 0;
        long long y = 0;
        if (!(std::cin >> nom >> genre >> x >> y)) {
            return 0;
        }

        const Point projectionMonde = projeter(x, y, centreX, centreY, zoom,
                                                largeurFenetre, hauteurFenetre);
        Point avant{x, y};
        if (genre == "MAIN") {
            avant = projectionMonde;
        }

        const Point apres = projeter(avant.first, avant.second, centreX, centreY, zoom,
                                     largeurFenetre, hauteurFenetre);
        Point voulu = genre == "ECRAN" ? Point{x, y} : projectionMonde;

        const bool justeAvant = avant == voulu;
        const bool justeApres = apres == voulu;
        std::string statut;
        if (justeAvant && justeApres) {
            statut = "INTACT";
            ++intacts;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            ++repares;
        } else if (justeAvant && !justeApres) {
            statut = "CASSE";
            ++casses;
        } else {
            // Le modèle de l'énoncé ne prévoit pas ce quatrième cas.
            statut = "CASSE";
            ++casses;
        }

        std::cout << nom << " AVANT " << avant.first << ' ' << avant.second
                  << " APRES " << apres.first << ' ' << apres.second << ' '
                  << statut << '\n';
    }

    std::cout << "REPARES " << repares << '\n';
    std::cout << "CASSES " << casses << '\n';
    std::cout << "INTACTS " << intacts << '\n';
    return 0;
}
