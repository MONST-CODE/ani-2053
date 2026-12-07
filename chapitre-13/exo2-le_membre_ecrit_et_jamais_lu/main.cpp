#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Membre {
    std::string nom;
    bool ecrit = false;
    bool lu = false;
    std::string premierLieuEcriture;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Membre> membres;
    std::unordered_map<std::string, std::size_t> indexMembres;
    std::vector<std::pair<std::string, std::string>> getters;
    std::unordered_set<std::string> gettersAppeles;
    std::unordered_map<std::string, std::string> premieresEcritures;
    std::unordered_set<std::string> lecturesDirectes;
    std::string ligne;
    std::size_t ignores = 0;

    while (std::getline(std::cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        std::istringstream entree(ligne);
        std::string lieu;
        std::string genre;
        if (!(entree >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ++ignores;
            continue;
        }

        std::string a;
        if (genre == "DECL" || genre == "ECRIT" || genre == "LU") {
            if (!(entree >> a)) {
                continue;
            }
            if (genre == "DECL") {
                if (indexMembres.find(a) == indexMembres.end()) {
                    indexMembres.emplace(a, membres.size());
                    membres.push_back(Membre{a, false, false, ""});
                }
            } else if (genre == "LU") {
                lecturesDirectes.insert(a);
            } else {
                premieresEcritures.emplace(a, lieu);
            }
        } else if (genre == "GETTER") {
            std::string getter;
            std::string membre;
            if (entree >> getter >> membre) {
                getters.emplace_back(getter, membre);
            }
        } else if (genre == "APPEL") {
            if (entree >> a) {
                gettersAppeles.insert(a);
            }
        }
    }

    for (Membre& membre : membres) {
        const auto ecriture = premieresEcritures.find(membre.nom);
        if (ecriture != premieresEcritures.end()) {
            membre.ecrit = true;
            membre.premierLieuEcriture = ecriture->second;
        }
        membre.lu = lecturesDirectes.find(membre.nom) != lecturesDirectes.end();
    }

    std::unordered_set<std::string> membresLusParGetter;
    for (const auto& relation : getters) {
        if (gettersAppeles.find(relation.first) != gettersAppeles.end()) {
            membresLusParGetter.insert(relation.second);
        }
    }

    std::size_t morts = 0;
    for (const Membre& membre : membres) {
        if (!membre.ecrit) {
            std::cout << membre.nom << " JAMAIS_ECRIT\n";
        } else if (membre.lu || membresLusParGetter.find(membre.nom) != membresLusParGetter.end()) {
            std::cout << membre.nom << " VIVANT\n";
        } else {
            std::cout << membre.nom << " MORT " << membre.premierLieuEcriture << '\n';
            ++morts;
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';
    return 0;
}
