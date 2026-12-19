#include <iostream>
#include <cstdint>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t sommets = 0, uv = 0, normales = 0, faces = 0, triangles = 0;
    std::uint64_t objets = 0;
    bool uvUtilisees = false;
    std::string nomsObjets;
    std::string ligne;

    while (std::getline(std::cin, ligne)) {
        std::istringstream entree(ligne);
        std::string type;
        if (!(entree >> type)) continue;

        if (type == "v") {
            ++sommets;
        } else if (type == "vt") {
            ++uv;
        } else if (type == "vn") {
            ++normales;
        } else if (type == "o") {
            std::string nom;
            if (entree >> nom) {
                ++objets;
                if (!nomsObjets.empty()) nomsObjets += ' ';
                nomsObjets += nom;
            }
        } else if (type == "f") {
            // Les UV déclarées par vt ne comptent que si un coin de face en référence une.
            ++faces;
            std::string coin;
            std::uint64_t coins = 0;
            while (entree >> coin) {
                ++coins;
                const std::size_t premierSlash = coin.find('/');
                if (premierSlash != std::string::npos) {
                    const std::size_t deuxiemeSlash = coin.find('/', premierSlash + 1);
                    const std::size_t finUv = deuxiemeSlash == std::string::npos ? coin.size() : deuxiemeSlash;
                    if (finUv > premierSlash + 1) uvUtilisees = true;
                }
            }
            if (coins >= 3) triangles += coins - 2;
        }
        // Les commentaires, groupes, matériaux et autres mots ne changent pas ce bilan.
    }

    std::cout << "SOMMETS " << sommets << '\n';
    std::cout << "UV " << uv << '\n';
    std::cout << "NORMALES " << normales << '\n';
    std::cout << "FACES " << faces << '\n';
    std::cout << "TRIANGLES " << triangles << '\n';
    std::cout << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << '\n';
    std::cout << "OBJETS " << objets;
    if (objets > 0) std::cout << ' ' << nomsObjets;
    std::cout << '\n';
    return 0;
}
