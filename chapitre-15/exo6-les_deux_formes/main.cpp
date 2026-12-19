#include <cstdint>
#include <iostream>
#include <set>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t elements = 0, taille = 0;
    if (!(std::cin >> elements >> taille)) return 0;
    int m = 0;
    std::cin >> m;

    std::uint64_t totalInverse = 0, totalInstantane = 0;
    std::uint64_t inversesAcrire = 0, plusCheres = 0;
    std::set<std::string> genres;

    for (int i = 0; i < m; ++i) {
        std::string operation;
        std::cin >> operation;
        std::uint64_t k = 0;
        if (operation != "REORDONNER") std::cin >> k;

        std::uint64_t inverse = 0;
        if (operation == "DEPLACER") inverse = 8 + 4 * k;
        else if (operation == "TOURNER") inverse = 4 + 4 * k;
        else if (operation == "REORDONNER") inverse = 8;
        else if (operation == "SUPPRIMER") inverse = k * (taille + 4);
        else if (operation == "RANGER") inverse = 12 * k;
        else if (operation == "AJOUTER") inverse = 4 * k;
        else return 1;

        // L'instantané est pris avant l'opération, avec la taille du document à cet instant.
        const std::uint64_t instantane = elements * taille;
        const bool garderInverse = inverse < instantane;
        std::cout << operation << " INVERSE " << inverse << " INSTANTANE " << instantane
                  << " RETENU " << (garderInverse ? "INVERSE" : "INSTANTANE") << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;
        if (genres.insert(operation).second) ++inversesAcrire;
        if (!garderInverse) ++plusCheres;

        if (operation == "SUPPRIMER") elements -= k;
        else if (operation == "AJOUTER") elements += k;
    }

    std::cout << "TOTAL_INVERSE " << totalInverse << '\n';
    std::cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    std::cout << "INVERSES_A_ECRIRE " << inversesAcrire << '\n';
    std::cout << "PLUS_CHERES " << plusCheres << '\n';
    std::cout << "ELEMENTS " << elements << '\n';
    return 0;
}
