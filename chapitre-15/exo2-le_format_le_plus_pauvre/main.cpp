#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t binaires = 0, textes = 0, sommets = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (ligne.empty()) continue;
        std::istringstream entree(ligne);
        std::string commande;
        entree >> commande;

        if (commande == "FICHIER") {
            std::string nom;
            std::uint64_t taille = 0, triangles = 0;
            if (!(entree >> nom >> taille >> triangles)) continue;

            // La taille est le critère demandé : le contenu du fichier n'est pas lu.
            const bool binaire = taille >= 84 && taille - 84 == 50 * triangles;
            if (binaire) {
                const std::uint64_t nbSommets = 3 * triangles;
                ++binaires;
                sommets += nbSommets;
                std::cout << nom << " BINAIRE " << triangles << " TRIANGLES "
                          << nbSommets << " SOMMETS\n";
            } else {
                ++textes;
                std::cout << nom << " TEXTE\n";
            }
        } else if (commande == "EXPORT") {
            std::string nom;
            std::uint64_t triangles = 0;
            if (!(entree >> nom >> triangles)) continue;
            std::cout << nom << " TAILLE " << 84 + 50 * triangles << '\n';
        } else if (commande == "SOURCE") {
            std::vector<std::string> gardees, perdues;
            std::string propriete;
            while (entree >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    gardees.push_back(propriete);
                } else {
                    perdues.push_back(propriete);
                }
            }
            std::cout << "GARDE";
            if (gardees.empty()) std::cout << " AUCUNE";
            for (const auto &p : gardees) std::cout << ' ' << p;
            std::cout << '\n' << "PERDU";
            if (perdues.empty()) std::cout << " AUCUNE";
            for (const auto &p : perdues) std::cout << ' ' << p;
            std::cout << '\n';
        }
    }

    std::cout << "BINAIRES " << binaires << '\n';
    std::cout << "TEXTES " << textes << '\n';
    std::cout << "SOMMETS " << sommets << '\n';
    return 0;
}
