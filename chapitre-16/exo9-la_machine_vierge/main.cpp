#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

struct Besoin { std::string nom, moment; };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Besoin> besoins;
    std::unordered_set<std::string> livres;
    std::vector<std::string> actions;
    std::string commande;
    while (std::cin >> commande) {
        if (commande == "BESOIN") {
            Besoin b; std::cin >> b.nom >> b.moment; besoins.push_back(b);
        } else if (commande == "LIVRE") {
            std::string nom; std::cin >> nom; livres.insert(nom);
        } else if (commande == "SEANCE") {
            std::string action;
            std::getline(std::cin, action);
            std::size_t debut = 0;
            while (debut < action.size()) {
                while (debut < action.size() && action[debut] == ' ') ++debut;
                if (debut >= action.size()) break;
                std::size_t fin = action.find(' ', debut);
                if (fin == std::string::npos) fin = action.size();
                actions.push_back(action.substr(debut, fin - debut));
                debut = fin + 1;
            }
        }
    }

    std::vector<std::string> moments{"LANCEMENT"};
    for (const std::string &a : actions) moments.push_back(a);
    int essais = 0, ajoutes = 0;
    while (true) {
        ++essais;
        bool manque = false;
        std::string momentManque, nomManquant;
        for (const std::string &moment : moments) {
            for (const Besoin &b : besoins) {
                if (b.moment == moment && !livres.count(b.nom)) {
                    manque = true; momentManque = moment; nomManquant = b.nom; break;
                }
            }
            if (manque) break;
        }
        if (!manque) {
            std::cout << "ESSAI " << essais << " OK\n";
            break;
        }
        std::cout << "ESSAI " << essais << ' ' << momentManque << " MANQUE " << nomManquant << '\n';
        if (livres.insert(nomManquant).second) ++ajoutes;
    }

    std::unordered_set<std::string> momentsVus(moments.begin(), moments.end());
    std::unordered_set<std::string> risquesVus;
    std::vector<std::string> risques;
    for (const Besoin &b : besoins)
        if (!momentsVus.count(b.moment) && !livres.count(b.nom) && risquesVus.insert(b.nom).second)
            risques.push_back(b.nom);

    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "AJOUTES " << ajoutes << '\n';
    std::cout << "RISQUES";
    if (risques.empty()) std::cout << " AUCUN";
    else for (const std::string &nom : risques) std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
