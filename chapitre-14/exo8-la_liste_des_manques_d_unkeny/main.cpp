#include <iostream>
#include <string>
#include <vector>

struct Missing {
    std::string name;
    int category = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<Missing> groups[4];
    long long offered = 0;
    long long debts = 0;
    long long excluded = 0;
    for (long long i = 0; i < n; ++i) {
        std::string kind;
        std::cin >> kind;
        if (kind == "QUESTION") {
            std::string name, answer, value, cost;
            std::cin >> name >> answer >> value >> cost;
            if (answer == "OUI") {
                ++offered;
                continue;
            }
            int category = 0;
            if (value == "FORTE" && cost == "FAIBLE") category = 0;
            else if (value == "FORTE" && cost == "ELEVE") category = 1;
            else if (value == "FAIBLE" && cost == "FAIBLE") category = 2;
            else category = 3;
            groups[category].push_back({name, category});
        } else {
            std::string name;
            std::cin >> name;
            if (kind == "DETTE") ++debts;
            else ++excluded;
        }
    }

    const char* labels[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"};
    long long missing = 0;
    for (const auto& group : groups) {
        missing += static_cast<long long>(group.size());
    }
    for (int category = 0; category < 4; ++category) {
        for (const Missing& item : groups[category]) {
            std::cout << item.name << ' ' << labels[category] << '\n';
        }
    }

    const std::string decision = missing == 0 ? "VIDE"
                                 : (missing >= 3 && groups[3].empty()) ? "SANS_REFUS"
                                                                       : "DECIDEE";
    std::cout << "OFFERTS " << offered << '\n';
    std::cout << "MANQUES " << missing << '\n';
    std::cout << "DETTES " << debts << '\n';
    std::cout << "ECARTES " << excluded << '\n';
    std::cout << "LISTE " << decision << '\n';
    return 0;
}
