#include <array>
#include <iostream>
#include <string>
#include <vector>

struct Entry {
    long long minute = 0;
    std::string action;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Entry> entries;
    Entry entry;
    while (std::cin >> entry.minute >> entry.action) {
        entries.push_back(entry);
        if (entry.action == "FIN") {
            break;
        }
    }

    const std::array<std::string, 5> actions = {"MESURE", "CARTE", "LISTE", "PROPOSITION", "SOURCE"};
    std::array<long long, 5> durations{};
    std::array<long long, 4> firstIndex = {-1, -1, -1, -1};
    long long sourceBeforeCard = 0;
    long long livrables = 0;
    long long elapsed = 0;
    long long firstCardMinute = -1;

    if (!entries.empty()) {
        const long long startMinute = entries.front().minute;
        const long long endMinute = entries.back().minute;
        elapsed = endMinute - startMinute;

        for (std::size_t i = 0; i < entries.size(); ++i) {
            const long long duration = i + 1 < entries.size() ? entries[i + 1].minute - entries[i].minute : 0;
            for (std::size_t action = 0; action < actions.size(); ++action) {
                if (entries[i].action == actions[action]) {
                    durations[action] += duration;
                    if (action < 4 && firstIndex[action] == -1) {
                        firstIndex[action] = static_cast<long long>(i);
                    }
                    if (action == 1 && firstCardMinute == -1) {
                        firstCardMinute = entries[i].minute;
                    }
                }
            }
        }

        for (std::size_t i = 0; i < 4; ++i) {
            if (firstIndex[i] != -1) {
                ++livrables;
            }
        }
        for (std::size_t i = 0; i < entries.size(); ++i) {
            if (entries[i].action == "SOURCE" && (firstCardMinute == -1 || entries[i].minute < firstCardMinute)) {
                if (i + 1 < entries.size()) {
                    sourceBeforeCard += entries[i + 1].minute - entries[i].minute;
                }
            }
        }
    }

    bool ordered = livrables == 4;
    if (ordered) {
        ordered = firstIndex[0] < firstIndex[1] && firstIndex[1] < firstIndex[2] && firstIndex[2] < firstIndex[3];
    }

    std::string verdict;
    if (livrables < 4) verdict = "INCOMPLET";
    else if (!ordered) verdict = "DESORDRE";
    else if (sourceBeforeCard > 0) verdict = "SOURCE_TROP_TOT";
    else if (elapsed > 120) verdict = "HORS_TEMPS";
    else verdict = "METHODE_TENUE";

    std::cout << "MESURE " << durations[0] << '\n';
    std::cout << "CARTE " << durations[1] << '\n';
    std::cout << "LISTE " << durations[2] << '\n';
    std::cout << "PROPOSITION " << durations[3] << '\n';
    std::cout << "SOURCE " << durations[4] << '\n';
    std::cout << "SOURCE_AVANT_CARTE " << sourceBeforeCard << '\n';
    std::cout << "LIVRABLES " << livrables << '\n';
    std::cout << "TEMPS " << elapsed << '\n';
    std::cout << "VERDICT " << verdict << '\n';
    return 0;
}
