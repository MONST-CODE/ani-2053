#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Calculation {
    std::string name;
    long long count = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::set<std::string> offered;
    std::vector<Calculation> calculations;
    std::map<std::string, std::size_t> index;
    long long calls = 0;
    std::string first;

    while (std::cin >> first) {
        if (first == "OFFRE") {
            std::string name;
            std::cin >> name;
            offered.insert(name);
        } else {
            std::string action, name;
            std::cin >> action >> name;
            if (action == "APPELLE") {
                ++calls;
            } else if (action == "CALCULE") {
                auto found = index.find(name);
                if (found == index.end()) {
                    index[name] = calculations.size();
                    calculations.push_back({name, 0});
                    found = index.find(name);
                }
                ++calculations[found->second].count;
            }
        }
    }

    long long missingCount = 0;
    long long duplicateCount = 0;
    long long bestCount = -1;
    std::string firstMissing = "AUCUN";
    for (const Calculation& item : calculations) {
        if (offered.find(item.name) != offered.end()) {
            ++duplicateCount;
            std::cout << item.name << " DOUBLON " << item.count << '\n';
        } else {
            ++missingCount;
            std::cout << item.name << " MANQUE " << item.count << '\n';
            if (item.count > bestCount) {
                bestCount = item.count;
                firstMissing = item.name;
            }
        }
    }

    std::cout << "APPELS " << calls << '\n';
    std::cout << "MANQUES " << missingCount << '\n';
    std::cout << "DOUBLONS " << duplicateCount << '\n';
    std::cout << "PREMIER_MANQUE " << firstMissing << '\n';
    return 0;
}
