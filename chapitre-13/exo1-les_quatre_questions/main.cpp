#include <iostream>
#include <string>
#include <vector>

struct Defaut {
    std::string nom;
    std::string arrive;
    std::string lu;
    std::string ailleurs;
    std::string temoin;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string etiquette;
    long long couts[4]{};
    if (!(std::cin >> etiquette >> couts[0] >> couts[1] >> couts[2] >> couts[3])) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    std::vector<Defaut> defauts;
    defauts.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        Defaut d;
        std::string mot;
        if (!(std::cin >> d.nom >> mot >> d.arrive
                      >> mot >> d.lu
                      >> mot >> d.ailleurs
                      >> mot >> d.temoin)) {
            return 0;
        }
        defauts.push_back(d);
    }

    long long chezVous = 0;
    long long enDessous = 0;
    long long minutesTotal = 0;
    std::vector<std::string> plusUneHeure;

    for (const Defaut& d : defauts) {
        int questions = 1;
        long long minutes = couts[0];
        std::string etage;

        if (d.arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            ++questions;
            minutes += couts[1];
            if (d.lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                ++questions;
                minutes += couts[2];
                if (d.ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    ++questions;
                    minutes += couts[3];
                    etage = d.temoin == "REPRODUIT" ? "EN_DESSOUS" : "CHEZ_VOUS";
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            ++chezVous;
        } else {
            ++enDessous;
        }
        minutesTotal += minutes;
        if (minutes > 60) {
            plusUneHeure.push_back(d.nom);
        }

        std::cout << d.nom << ' ' << etage << ' ' << questions << ' ' << minutes << '\n';
    }

    std::cout << "CHEZ_VOUS " << chezVous << '\n';
    std::cout << "EN_DESSOUS " << enDessous << '\n';
    std::cout << "MINUTES " << minutesTotal << '\n';
    std::cout << "PLUS_D_UNE_HEURE";
    if (plusUneHeure.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : plusUneHeure) {
            std::cout << ' ' << nom;
        }
    }
    std::cout << '\n';
    return 0;
}
