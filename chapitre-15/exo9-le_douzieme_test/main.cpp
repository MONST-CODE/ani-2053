#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t profondeur = 0;
    std::int64_t valeur = 0;
    if (!(std::cin >> profondeur >> valeur)) return 0;

    std::vector<std::int64_t> passes;
    std::vector<std::int64_t> futurs;
    std::uint64_t empiles = 0, fusionnes = 0, oublies = 0;
    std::int64_t dernierGeste = 0;
    std::string ordre;

    while (std::cin >> ordre) {
        if (ordre == "AVANT") {
            std::int64_t geste = 0;
            std::cin >> geste;
            if (geste != 0 && geste == dernierGeste && !passes.empty()) {
                ++fusionnes;
                continue;
            }

            dernierGeste = geste;
            passes.push_back(valeur);
            ++empiles;
            futurs.clear();
            if (passes.size() > profondeur) {
                passes.erase(passes.begin());
                ++oublies;
            }
        } else if (ordre == "POSER") {
            std::cin >> valeur;
        } else if (ordre == "FIN") {
            dernierGeste = 0;
        } else if (ordre == "ANNULER") {
            // Même sans état à restaurer, cette commande termine le geste courant.
            dernierGeste = 0;
            if (passes.empty()) {
                std::cout << "ANNULER RIEN\n";
            } else {
                futurs.push_back(valeur);
                valeur = passes.back();
                passes.pop_back();
                std::cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            // Refaire rompt lui aussi la fusion, y compris quand le futur est vide.
            dernierGeste = 0;
            if (futurs.empty()) {
                std::cout << "REFAIRE RIEN\n";
            } else {
                passes.push_back(valeur);
                valeur = futurs.back();
                futurs.pop_back();
                std::cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passes.clear();
            futurs.clear();
            dernierGeste = 0;
        }
    }

    std::cout << "VALEUR " << valeur << '\n';
    std::cout << "PASSES " << passes.size() << '\n';
    std::cout << "FUTURS " << futurs.size() << '\n';
    std::cout << "EMPILES " << empiles << '\n';
    std::cout << "FUSIONNES " << fusionnes << '\n';
    std::cout << "OUBLIES " << oublies << '\n';
    return 0;
}
