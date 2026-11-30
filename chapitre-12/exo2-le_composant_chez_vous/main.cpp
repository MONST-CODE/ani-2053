#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string keyword;
    long long interval = 0;
    std::string document;
    if (!(std::cin >> keyword >> interval) || keyword != "INTERVALLE" || interval <= 0) {
        return 0;
    }
    if (!(std::cin >> keyword >> document) || keyword != "DOCUMENT") {
        return 0;
    }

    long long elapsedSinceSave = 0;
    long long instant = 0;
    bool changed = false;
    bool diskOk = true;
    long long backups = 0;
    long long errors = 0;

    while (std::cin >> keyword) {
        if (keyword == "TOUCH") {
            changed = true;
        } else if (keyword == "TICK") {
            long long delta = 0;
            if (!(std::cin >> delta)) {
                break;
            }
            if (delta > 0) {
                elapsedSinceSave += delta;
                instant += delta;
            }
            if (changed && elapsedSinceSave >= interval) {
                if (diskOk) {
                    std::cout << instant << " SECOURS\n";
                    ++backups;
                    changed = false;
                    elapsedSinceSave = 0;
                } else {
                    std::cout << instant << " ECHEC\n";
                    ++errors;
                }
            }
        } else if (keyword == "CTRL_S") {
            if (diskOk) {
                std::cout << instant << " MANUELLE\n";
                changed = false;
                elapsedSinceSave = 0;
            } else {
                std::cout << instant << " MANUELLE_ECHEC\n";
                ++errors;
            }
        } else if (keyword == "DISQUE") {
            std::string state;
            if (!(std::cin >> state)) {
                break;
            }
            diskOk = (state == "OK");
        }
    }

    std::cout << "SAUVEGARDES " << backups << '\n';
    std::cout << "ECHECS " << errors << '\n';
    std::cout << "EN_ATTENTE " << (changed ? "OUI" : "NON") << '\n';
    if (document == "-") {
        std::cout << "SECOURS_NOM planche-sans-nom.nkref.auto\n";
    } else {
        std::cout << "SECOURS_NOM " << document << ".auto\n";
    }
    return 0;
}
