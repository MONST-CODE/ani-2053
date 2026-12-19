#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    // Une propriété n'a de sens qu'avec le format auquel elle appartient.
    std::map<std::pair<std::string, std::string>, std::string> contrat;
    for (int i = 0; i < n; ++i) {
        std::string format, propriete, etat;
        std::cin >> format >> propriete >> etat;
        contrat[{format, propriete}] = etat;
    }

    int m = 0;
    std::cin >> m;
    int portees = 0, definitives = 0, revisables = 0, muettes = 0;
    std::set<std::string> dejaDocumentes;
    std::vector<std::string> aDocumenter;

    for (int i = 0; i < m; ++i) {
        std::string format, propriete;
        std::cin >> format >> propriete;

        const auto trouve = contrat.find({format, propriete});
        std::string verdict;
        if (trouve == contrat.end()) {
            verdict = "MUET";
            ++muettes;
            if (dejaDocumentes.insert(format).second) {
                aDocumenter.push_back(format);
            }
        } else if (trouve->second == "LU") {
            verdict = "PORTE";
            ++portees;
        } else if (trouve->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        } else { // CHARGEUR_NON : le format le permet encore.
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }
        std::cout << format << ' ' << propriete << ' ' << verdict << '\n';
    }

    std::cout << "PORTEES " << portees << '\n';
    std::cout << "DEFINITIVES " << definitives << '\n';
    std::cout << "REVISABLES " << revisables << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "A_DOCUMENTER";
    if (aDocumenter.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &format : aDocumenter) std::cout << ' ' << format;
    }
    std::cout << '\n';
    return 0;
}
