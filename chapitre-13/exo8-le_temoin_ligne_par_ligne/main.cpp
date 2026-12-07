#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct LigneProgramme {
    int numero = 0;
    std::string auteur;
    std::vector<int> dependances;
    std::string texte;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string etiquette;
    int nombreDefauts = 0;
    if (!(std::cin >> etiquette >> nombreDefauts) || etiquette != "DEFAUT" || nombreDefauts < 1) {
        return 0;
    }

    std::vector<int> lignesDefaut(static_cast<std::size_t>(nombreDefauts));
    for (int& numero : lignesDefaut) {
        if (!(std::cin >> numero)) {
            return 0;
        }
    }

    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }
    std::string ligne;
    std::getline(std::cin, ligne);

    std::vector<LigneProgramme> programme;
    programme.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        if (!std::getline(std::cin, ligne)) {
            return 0;
        }
        std::istringstream entree(ligne);
        LigneProgramme instruction;
        int nombreDependances = 0;
        if (!(entree >> instruction.numero >> instruction.auteur >> nombreDependances) ||
            nombreDependances < 0) {
            return 0;
        }
        instruction.dependances.resize(static_cast<std::size_t>(nombreDependances));
        for (int& dependance : instruction.dependances) {
            if (!(entree >> dependance)) {
                return 0;
            }
        }
        std::getline(entree, instruction.texte);
        if (!instruction.texte.empty() && instruction.texte.front() == ' ') {
            instruction.texte.erase(instruction.texte.begin());
        }
        programme.push_back(instruction);
    }

    std::vector<bool> gardees(programme.size(), true);
    std::vector<int> decisives;
    int refus = 0;
    int essais = 0;

    for (std::size_t position = programme.size(); position > 0; --position) {
        const std::size_t index = position - 1;
        const int candidate = programme[index].numero;
        ++essais;
        gardees[index] = false;

        bool compile = true;
        for (std::size_t i = 0; i < programme.size() && compile; ++i) {
            if (!gardees[i]) {
                continue;
            }
            for (int dependance : programme[i].dependances) {
                if (dependance >= 1 && dependance <= n && !gardees[static_cast<std::size_t>(dependance - 1)]) {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile) {
            gardees[index] = true;
            ++refus;
            continue;
        }

        bool defautPresent = true;
        for (int numeroDefaut : lignesDefaut) {
            if (numeroDefaut < 1 || numeroDefaut > n ||
                !gardees[static_cast<std::size_t>(numeroDefaut - 1)]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardees[index] = true;
            decisives.push_back(candidate);
        }
    }

    int nombreGardees = 0;
    int plusPetiteDecisiveApp = 0;
    for (std::size_t i = 0; i < programme.size(); ++i) {
        if (gardees[i]) {
            ++nombreGardees;
            std::cout << programme[i].numero << ' ' << programme[i].texte << '\n';
        }
    }

    std::sort(decisives.begin(), decisives.end());
    for (int numero : decisives) {
        const auto it = std::find_if(programme.begin(), programme.end(),
                                     [numero](const LigneProgramme& p) { return p.numero == numero; });
        if (it != programme.end() && it->auteur == "APP" &&
            (plusPetiteDecisiveApp == 0 || numero < plusPetiteDecisiveApp)) {
            plusPetiteDecisiveApp = numero;
        }
    }

    std::cout << "LIGNES " << nombreGardees << '\n';
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "DECISIVES";
    for (int numero : decisives) {
        std::cout << ' ' << numero;
    }
    std::cout << '\n';
    if (plusPetiteDecisiveApp != 0) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteDecisiveApp << '\n';
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }
    return 0;
}
