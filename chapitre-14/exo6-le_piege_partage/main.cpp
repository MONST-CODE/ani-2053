#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Trap {
    std::string name;
    std::set<std::string> applications;
    long long comments = 0;
};
struct Fix {
    std::string place;
    long long callers = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<Trap> traps;
    std::map<std::string, std::size_t> trapIndex;
    for (long long i = 0; i < n; ++i) {
        std::string app, location, label;
        std::cin >> app >> location >> label;
        auto found = trapIndex.find(label);
        if (found == trapIndex.end()) {
            trapIndex[label] = traps.size();
            traps.push_back({label, {}, 0});
            found = trapIndex.find(label);
        }
        traps[found->second].applications.insert(app);
        ++traps[found->second].comments;
    }

    long long m = 0;
    std::cin >> m;
    std::map<std::string, Fix> bestFix;
    for (long long i = 0; i < m; ++i) {
        std::string label, place;
        long long callers = 0;
        std::cin >> label >> place >> callers;
        const auto found = bestFix.find(label);
        if (found == bestFix.end()) {
            bestFix.emplace(label, Fix{place, callers});
        } else if (callers < found->second.callers) {
            found->second = {place, callers};
        }
    }

    long long libraryCount = 0;
    long long localCount = 0;
    long long avoidedComments = 0;
    long long brokenCallers = 0;
    for (const Trap& trap : traps) {
        if (trap.applications.size() < 2) {
            ++localCount;
            std::cout << trap.name << " LOCAL " << trap.applications.size() << '\n';
            continue;
        }
        ++libraryCount;
        avoidedComments += trap.comments;
        const auto fix = bestFix.find(trap.name);
        if (fix == bestFix.end()) {
            std::cout << trap.name << " BIBLIOTHEQUE " << trap.applications.size() << " CORRIGER AUCUN\n";
        } else {
            brokenCallers += fix->second.callers;
            std::cout << trap.name << " BIBLIOTHEQUE " << trap.applications.size()
                      << " CORRIGER " << fix->second.place << " CASSE " << fix->second.callers << '\n';
        }
    }

    std::cout << "BIBLIOTHEQUE " << libraryCount << '\n';
    std::cout << "LOCAUX " << localCount << '\n';
    std::cout << "COMMENTAIRES_EVITES " << avoidedComments << '\n';
    std::cout << "CASSE_TOTAL " << brokenCallers << '\n';
    return 0;
}
