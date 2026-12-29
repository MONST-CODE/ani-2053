#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Ligne {
    std::string commande;
    std::string a;
    std::string b;
    int couche = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Ligne> lignes;
    std::unordered_map<std::string, int> couches;
    std::string commande;
    int couche1 = 0, couche2 = 0, couche3 = 0;

    while (std::cin >> commande) {
        Ligne ligne;
        ligne.commande = commande;
        if (commande == "COMPOSANT") {
            std::cin >> ligne.a >> ligne.couche;
            couches[ligne.a] = ligne.couche;
            if (ligne.couche == 1) ++couche1;
            else if (ligne.couche == 2) ++couche2;
            else if (ligne.couche == 3) ++couche3;
        } else if (commande == "UTILISE" || commande == "TESTE") {
            std::cin >> ligne.a >> ligne.b;
        } else {
            std::string reste;
            std::getline(std::cin, reste);
            continue;
        }
        lignes.push_back(ligne);
    }

    int montees = 0, gardeFou = 0, inconnus = 0;
    std::vector<std::string> aRevoir;
    std::unordered_set<std::string> dejaRevu;

    for (const Ligne &ligne : lignes) {
        if (ligne.commande == "COMPOSANT") continue;
        std::string verdict;
        const auto it = couches.find(ligne.a);
        if (it == couches.end()) {
            verdict = "INCONNU";
            ++inconnus;
        } else if (ligne.commande == "UTILISE") {
            const auto cible = couches.find(ligne.b);
            if (cible == couches.end()) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (it->second < cible->second) {
                verdict = "MONTEE";
                ++montees;
                if (dejaRevu.insert(ligne.a).second) aRevoir.push_back(ligne.a);
            } else verdict = "OK";
        } else if (it->second == 1 || it->second == 2) {
            verdict = "GARDE_FOU";
            ++gardeFou;
            if (dejaRevu.insert(ligne.a).second) aRevoir.push_back(ligne.a);
        } else verdict = "OK";

        std::cout << ligne.commande << ' ' << ligne.a << ' ' << ligne.b << ' ' << verdict << '\n';
    }

    std::cout << "COUCHE1 " << couche1 << '\n';
    std::cout << "COUCHE2 " << couche2 << '\n';
    std::cout << "COUCHE3 " << couche3 << '\n';
    std::cout << "MONTEES " << montees << '\n';
    std::cout << "GARDE_FOU " << gardeFou << '\n';
    std::cout << "INCONNUS " << inconnus << '\n';
    std::cout << "A_REVOIR";
    if (aRevoir.empty()) std::cout << " AUCUN";
    else for (const std::string &nom : aRevoir) std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
